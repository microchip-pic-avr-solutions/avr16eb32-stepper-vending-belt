/*
? [2026] Microchip Technology Inc. and its subsidiaries.
 
    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/

#include "position_control.h"
#include "stepper.h"
#include "mcc_generated_files/system/clock.h"
#include "mcc_generated_files/timer/tcb1.h"
#include "critical.h"

/*============================================================================
 * PRIVATE VARIABLES
 *============================================================================*/

static position_control_t   pos_ctrl;

// Capture data and timer ages are shared with TCB1/RTC interrupt callbacks
static volatile uint16_t    pwm_period_ticks;
static volatile uint16_t    pwm_high_ticks;
static volatile bool        pwm_capture_ready;
static volatile bool        pwm_capture_overflow;
static volatile uint16_t    pwm_age_ticks;
static volatile uint16_t    progress_ticks;
static bool                 sensor_initialized;
static int32_t              progress_position;
static uint8_t              arrival_samples;
static bool                 fresh_pwm;
static uint8_t              valid_pwm_frames;
static bool                 sensor_seen;
static bool                 sensor_filter_initialized;
static int32_t              filtered_sensor_position;
static uint8_t              wrong_way_frames;

/*============================================================================
 * PRIVATE API
 *============================================================================*/

static uint32_t AbsoluteInt32(int32_t value)
{
    uint32_t retVal = (uint32_t)value;
    if (value < 0) {
        int32_t tmp = (-(value + 1));
        retVal = (uint32_t)tmp + 1UL;
    }
    
    return retVal;
}

static int32_t DutyToPosition(uint16_t duty_permille)
{
    uint16_t duty = duty_permille;
    // Clamp duty cycle to valid range 
    if (duty_permille < PWM_MIN_DUTY_PERMILLE) {
        duty = PWM_MIN_DUTY_PERMILLE;
    }
    if (duty_permille > PWM_MAX_DUTY_PERMILLE) {
        duty = PWM_MAX_DUTY_PERMILLE;
    }
    
    // Linear mapping 
    int32_t duty_range = (int32_t)PWM_MAX_DUTY_PERMILLE - (int32_t)PWM_MIN_DUTY_PERMILLE;
    uint16_t tmp = duty - PWM_MIN_DUTY_PERMILLE;
    int32_t position = ((int32_t)tmp * MAX_POSITION_STEPS) / duty_range;

    return position;
}

static void PWMInputProcess(void)
{
    uint16_t period = 0U;
    uint16_t high = 0U;
    uint16_t age = 0U;
    bool ready = (bool)0U;
    bool overflow = (bool)0U;
    uint32_t min_period_ticks = (F_CPU / 2UL) / PWM_MAX_FREQ_HZ;
    uint32_t max_period_ticks = ((F_CPU / 2UL) + PWM_MIN_FREQ_HZ - 1U) /
                                PWM_MIN_FREQ_HZ;

    // Snapshot a complete capture before validating or filtering
    uint8_t sreg = Critical_Enter();
    ready = (bool)pwm_capture_ready;
    overflow = (bool)pwm_capture_overflow;
    period = (uint16_t)pwm_period_ticks;
    high = (uint16_t)pwm_high_ticks;
    age = (uint16_t)pwm_age_ticks;
    pwm_capture_ready = (bool)0U;
    pwm_capture_overflow = (bool)0U;
    Critical_Exit(sreg);
    fresh_pwm = (bool)ready;

    if (age >= PWM_TIMEOUT_TICKS) {
        pos_ctrl.pwm_valid = (bool)0U;
        valid_pwm_frames = 0U;
        return;
    }
    if (!ready) {
        return;
    }

    if (overflow) {
        pos_ctrl.pwm_valid = (bool)0U;
        valid_pwm_frames = 0U;
        return;
    }

    // TCB1 runs at 10 MHz, so each capture tick is 0.1 microseconds
    uint32_t period_us = ((uint32_t)period + 5UL) / 10UL;

    if (((uint32_t)period < min_period_ticks) ||
        ((uint32_t)period > max_period_ticks) ||
        high > period || high == 0U) {
        pos_ctrl.pwm_valid = false;
        valid_pwm_frames = 0U;
        pos_ctrl.pwm_period_us = (uint16_t)period_us;  // Store for debug 
        return;
    }

    // Both captures use the same timer clock, so duty is their direct ratio
    uint16_t duty_permille = (uint16_t)(((uint32_t)high * 1000UL) /
                                         (uint32_t)period);

    if (duty_permille > 1000U) {
        pos_ctrl.pwm_valid = false;
        valid_pwm_frames = 0U;
        return;
    }

    if (valid_pwm_frames < 3U) {
        valid_pwm_frames++;
    }

    // Limits use the unfiltered duty cycle, not a delayed average
    pos_ctrl.pwm_duty_permille = duty_permille;

    pos_ctrl.pwm_period_us = (uint16_t)period_us;
    pos_ctrl.pwm_valid = true;

    // Filter PWM quantization/jitter before using it for position decisions
    int32_t raw_position = DutyToPosition(duty_permille);
    if (!sensor_filter_initialized) {
        filtered_sensor_position = raw_position;
        sensor_filter_initialized = true;
    } else {
        int32_t delta = raw_position - filtered_sensor_position;
        filtered_sensor_position += delta / SENSOR_FILTER_DIVISOR;
    }
    pos_ctrl.sensor_position = filtered_sensor_position;
}


 //Recover from a position-control disturbance without exposing a transient
 //sensor event as a customer-facing fault. The motor is always stopped first,
 //then the current filtered position becomes the origin of a bounded retry.
 
static bool RecoverFromMotionIssue(position_error_t reason)
{
    Stepper_Stop();

    // Rebase bounded retries at measured position; stop permanently at the limit
    if (pos_ctrl.recovery_count >= MAX_RECOVERY_ATTEMPTS) {
        pos_ctrl.error = reason;
        pos_ctrl.state = (position_state_t)POS_STATE_ERROR;
        pos_ctrl.trigger_pending = (bool)0U;
        pos_ctrl.fault_branch = 3U;
        pos_ctrl.fault_position = (uint16_t)pos_ctrl.sensor_position;
        pos_ctrl.fault_origin = (uint16_t)pos_ctrl.current_position;
        pos_ctrl.fault_corrections = pos_ctrl.recovery_count;
        pos_ctrl.last_recovery = (position_error_t)reason;
        return false;
    }

    pos_ctrl.recovery_count++;
    pos_ctrl.last_recovery = reason;
    pos_ctrl.fault_branch = 3U;
    pos_ctrl.fault_position = (uint16_t)pos_ctrl.sensor_position;
    pos_ctrl.fault_origin = (uint16_t)pos_ctrl.current_position;
    pos_ctrl.fault_corrections = pos_ctrl.recovery_count;

    pos_ctrl.current_position = pos_ctrl.sensor_position;
    progress_position = pos_ctrl.sensor_position;
    uint8_t sreg = Critical_Enter();
    progress_ticks = 0U;
    Critical_Exit(sreg);
    arrival_samples = 0U;
    wrong_way_frames = 0U;
    pos_ctrl.error = (position_error_t)POS_ERROR_NONE;
    pos_ctrl.state = (position_state_t)POS_STATE_IDLE;
    pos_ctrl.trigger_pending = true;
    return true;
}

/*============================================================================
 * PUBLIC API
 *============================================================================*/

void PositionControl_Init(void)
{
    pwm_period_ticks = 0U;
    pwm_high_ticks = 0U;
    pwm_capture_ready = (bool)0U;
    pwm_capture_overflow = (bool)0U;
    pwm_age_ticks = 0U;
    progress_ticks = 0U;
    progress_position = 0;
    fresh_pwm = false;
    pos_ctrl.state = (position_state_t)POS_STATE_IDLE;
    pos_ctrl.error = (position_error_t)POS_ERROR_NONE;
    pos_ctrl.current_position = 0;
    pos_ctrl.target_position = 0;
    pos_ctrl.sensor_position = 0;
    pos_ctrl.pwm_duty_permille = 0U;
    pos_ctrl.pwm_period_us = 0U;
    pos_ctrl.pwm_valid = (bool)0U;
    pos_ctrl.trigger_pending = (bool)0U;
    pos_ctrl.fault_branch = 0U;
    pos_ctrl.fault_position = 0U;
    pos_ctrl.fault_origin = 0U;
    pos_ctrl.fault_corrections = 0U;
    pos_ctrl.last_recovery = (position_error_t)POS_ERROR_NONE;
    pos_ctrl.recovery_count = 0U;
    sensor_initialized = (bool)0U;
    arrival_samples = 0U;
    valid_pwm_frames = 0U;
    sensor_seen = (bool)0U;
    sensor_filter_initialized = (bool)0U;
    filtered_sensor_position = 0;
    wrong_way_frames = 0U;

    pos_ctrl.max_speed = SPEED_LIMIT(DEGPS_TO_U16(DEFAULT_MAX_SPEED_DPS));
    pos_ctrl.acceleration = DEGPS_TO_U16(DEFAULT_ACCEL_DPS2 / 100.0);
    pos_ctrl.deceleration = DEGPS_TO_U16(DEFAULT_DECEL_DPS2 / 100.0);

    pwm_period_ticks = 0U;
    pwm_high_ticks = 0U;
    pwm_capture_ready = (bool)0U;
    pwm_capture_overflow = (bool)0U;
    pwm_age_ticks = (uint16_t)PWM_TIMEOUT_TICKS;
    progress_ticks = 0U;

    // Route PF1 through EVSYS into TCB1 frequency/pulse-width capture mode
    PORTF.PIN1CTRL = (uint8_t)((PORTF.PIN1CTRL & (uint8_t)~PORT_ISC_gm) |
                               PORT_ISC_INTDISABLE_gc);
    PORTF.EVGENCTRLA = (uint8_t)((PORTF.EVGENCTRLA & (uint8_t)~PORT_EVGEN0SEL_gm) |
                                 PORT_EVGEN0SEL_PIN1_gc);
    EVSYS.CHANNEL0 = (uint8_t)EVSYS_CHANNEL_PORTF_EV0_gc;
    EVSYS.USERTCB1CAPT = (uint8_t)EVSYS_USER_CHANNEL0_gc;

    TCB1_Stop();
    TCB1.CTRLB = (uint8_t)TCB_CNTMODE_FRQPW_gc;
    TCB1.EVCTRL = (uint8_t)(TCB_CAPTEI_bm | TCB_FILTER_bm);
    TCB1.CNT = (uint8_t)0U;
    TCB1.CCMP = (uint8_t)0U;
    TCB1.INTFLAGS = (uint8_t)(TCB_CAPT_bm | TCB_OVF_bm);
    TCB1.INTCTRL = (uint8_t)TCB_CAPT_bm;
    TCB1.CTRLA = (uint8_t)(TCB_CLKSEL_DIV2_gc | TCB_ENABLE_bm);
    uint8_t sreg = Critical_Enter();
    pwm_age_ticks = (uint16_t)0U;
    progress_ticks = (uint16_t)0U;
    Critical_Exit(sreg);
}

void PositionControl_Update(void)
{
    int32_t error = 0;
    uint16_t duty = 0U;
    bool wrong_way = (bool)0U;
    uint8_t sreg;

    PWMInputProcess();

    // Check if PWM is valid 
    if (!pos_ctrl.pwm_valid) {
        Stepper_Stop();
        arrival_samples = 0U;
        if (!sensor_seen) {
            return; // Wait for the first three PWM frames at power-up
        }
        // Hold the current target and resume when fresh PWM returns
        if (pos_ctrl.state != POS_STATE_ERROR) {
            pos_ctrl.state = POS_STATE_IDLE;
            pos_ctrl.error = POS_ERROR_NONE;
        }
        return;
    }

    if (!sensor_initialized && valid_pwm_frames >= 3) {
        sensor_seen = true;
        pos_ctrl.current_position = pos_ctrl.sensor_position;
        pos_ctrl.target_position = pos_ctrl.sensor_position;
        sensor_initialized = true;
        if (pos_ctrl.state != POS_STATE_ERROR) {
            pos_ctrl.error = POS_ERROR_NONE;
            pos_ctrl.state = POS_STATE_IDLE;
        }
    }

    if (pos_ctrl.state == POS_STATE_ERROR || !sensor_initialized) {
        return;
    }

    duty = pos_ctrl.pwm_duty_permille;
    error = pos_ctrl.target_position - pos_ctrl.sensor_position;

    // Capture quantization is small; stop conservatively at the end limits
    if (duty <= PWM_MIN_DUTY_PERMILLE && Stepper_IsMoving() &&
        pos_ctrl.target_position <= pos_ctrl.current_position) {
        Stepper_Stop();
        pos_ctrl.state = (pos_ctrl.target_position == MIN_POSITION_STEPS &&
                          pos_ctrl.sensor_position <= POSITION_TOLERANCE_STEPS) ? POS_STATE_ARRIVED : POS_STATE_ERROR;
        pos_ctrl.error = (pos_ctrl.state == POS_STATE_ERROR) ? POS_ERROR_LIMIT_MIN : POS_ERROR_NONE;
        pos_ctrl.trigger_pending = false;
        return;
    }
    if (duty >= PWM_MAX_DUTY_PERMILLE && Stepper_IsMoving() &&
        pos_ctrl.target_position >= pos_ctrl.current_position) {
        Stepper_Stop();
        pos_ctrl.state = (pos_ctrl.target_position == MAX_POSITION_STEPS &&
                          MAX_POSITION_STEPS - pos_ctrl.sensor_position <= POSITION_TOLERANCE_STEPS) ? POS_STATE_ARRIVED : POS_STATE_ERROR;
        pos_ctrl.error = (pos_ctrl.state == POS_STATE_ERROR) ? POS_ERROR_LIMIT_MAX : POS_ERROR_NONE;
        pos_ctrl.trigger_pending = false;
        return;
    }

    if (duty <= PWM_MIN_DUTY_PERMILLE + PWM_LIMIT_MARGIN_PERMILLE &&
        (error < 0 || (Stepper_IsMoving() && pos_ctrl.target_position < pos_ctrl.current_position))) {
        Stepper_Stop();
        pos_ctrl.current_position = pos_ctrl.sensor_position;
        pos_ctrl.state = (pos_ctrl.target_position == MIN_POSITION_STEPS &&
                          pos_ctrl.sensor_position <= POSITION_TOLERANCE_STEPS) ? POS_STATE_ARRIVED : POS_STATE_ERROR;
        pos_ctrl.error = (pos_ctrl.state == POS_STATE_ERROR) ? POS_ERROR_LIMIT_MIN : POS_ERROR_NONE;
        pos_ctrl.trigger_pending = false;
        return;
    }
    if (duty >= PWM_MAX_DUTY_PERMILLE - PWM_LIMIT_MARGIN_PERMILLE &&
        (error > 0 || (Stepper_IsMoving() && pos_ctrl.target_position > pos_ctrl.current_position))) {
        Stepper_Stop();
        pos_ctrl.current_position = pos_ctrl.sensor_position;
        pos_ctrl.state = (pos_ctrl.target_position == MAX_POSITION_STEPS &&
                          MAX_POSITION_STEPS - pos_ctrl.sensor_position <= POSITION_TOLERANCE_STEPS) ? POS_STATE_ARRIVED : POS_STATE_ERROR;
        pos_ctrl.error = (pos_ctrl.state == POS_STATE_ERROR) ? POS_ERROR_LIMIT_MAX : POS_ERROR_NONE;
        pos_ctrl.trigger_pending = false;
        return;
    }

    if (!pos_ctrl.trigger_pending) {
        Stepper_Stop();
        return;
    }

    wrong_way = ((pos_ctrl.target_position > pos_ctrl.current_position &&
                  pos_ctrl.sensor_position < pos_ctrl.current_position - WRONG_WAY_STEPS) ||
                 (pos_ctrl.target_position < pos_ctrl.current_position &&
                  pos_ctrl.sensor_position > pos_ctrl.current_position + WRONG_WAY_STEPS));
    // Count direction errors per new sensor frame
    if (fresh_pwm) {
        if (Stepper_IsMoving() && wrong_way) {
            if (wrong_way_frames < WRONG_WAY_CONFIRMATION_FRAMES) {
                wrong_way_frames++;
            }
        } else {
            wrong_way_frames = 0U;
        }
        if (wrong_way_frames >= WRONG_WAY_CONFIRMATION_FRAMES) {
            (void)RecoverFromMotionIssue(POS_ERROR_WRONG_DIRECTION);
            return;
        }
        else
        {
            // do nothing
        }
    }

    if (AbsoluteInt32(error) <= (uint32_t)POSITION_ARRIVED_STEPS) {
        Stepper_Stop();
        if (fresh_pwm && arrival_samples < POSITION_ARRIVAL_SAMPLES) {
            arrival_samples++;
        }
        if (arrival_samples >= POSITION_ARRIVAL_SAMPLES) {
            pos_ctrl.state = POS_STATE_ARRIVED;
            pos_ctrl.trigger_pending = false;
            pos_ctrl.current_position = pos_ctrl.sensor_position;
            pos_ctrl.error = POS_ERROR_NONE;
            return;
        }
        return;
    } else if (fresh_pwm) {
        arrival_samples = 0U;
    }

    if (Stepper_IsMoving() &&
        ((error < 0 && pos_ctrl.target_position > pos_ctrl.current_position) ||
         (error > 0 && pos_ctrl.target_position < pos_ctrl.current_position))) {
        (void)RecoverFromMotionIssue(POS_ERROR_OVERSHOOT);
        return;
    }
    else
    {
        // do nothing
    }

    if (!Stepper_IsMoving() &&
        AbsoluteInt32(error) <= (uint32_t)POSITION_TOLERANCE_STEPS) {
        Stepper_Stop();
        if (fresh_pwm && arrival_samples < POSITION_ARRIVAL_SAMPLES) {
            arrival_samples++;
        }
        else
        {
            // do nothing
        }
        if (arrival_samples >= POSITION_ARRIVAL_SAMPLES) {
            pos_ctrl.state = POS_STATE_ARRIVED;
            pos_ctrl.trigger_pending = false;
            pos_ctrl.current_position = pos_ctrl.sensor_position;
        }
        else
        {
            // do nothing
        }
        return;
    }

    if (fresh_pwm) {
        arrival_samples = 0U;
    }
    else
    {
        // do nothing
    }

    if (Stepper_IsMoving()) {
        uint16_t elapsed = 0U;
        sreg = Critical_Enter();
        elapsed = (uint16_t)progress_ticks;
        Critical_Exit(sreg);
        if (elapsed >= (uint16_t)PROGRESS_TIMEOUT_TICKS) {
            int32_t progress = pos_ctrl.sensor_position - progress_position;
            if (((pos_ctrl.target_position > pos_ctrl.current_position) && (progress < MIN_PROGRESS_STEPS)) ||
                ((pos_ctrl.target_position < pos_ctrl.current_position) && (progress > -MIN_PROGRESS_STEPS))) {
                (void)RecoverFromMotionIssue(POS_ERROR_STALL);
                return;
            }
            progress_position = pos_ctrl.sensor_position;
            sreg = Critical_Enter();
            progress_ticks = (uint16_t)0U;
            Critical_Exit(sreg);
        }
        if (!Stepper_Update()) {
            if (!RecoverFromMotionIssue(POS_ERROR_TIMEOUT)) {
                return;
            }
        }
    } else if (AbsoluteInt32(error) > (uint32_t)POSITION_TOLERANCE_STEPS) {
        if (pos_ctrl.state == POS_STATE_MOVING) {
            int32_t travel = pos_ctrl.sensor_position - pos_ctrl.current_position;
            if (((pos_ctrl.target_position > pos_ctrl.current_position) && (travel < MIN_PROGRESS_STEPS)) ||
                ((pos_ctrl.target_position < pos_ctrl.current_position) && (travel > -MIN_PROGRESS_STEPS))) {
                (void)RecoverFromMotionIssue(POS_ERROR_STALL);
                return;
            }
        }
        pos_ctrl.current_position = pos_ctrl.sensor_position;
        progress_position = pos_ctrl.sensor_position;
        sreg = Critical_Enter();
        progress_ticks = (uint16_t)0U;
        Critical_Exit(sreg);
        uint16_t vbus_mv = Stepper_GetVBus(VBUS_ADC);
        if (vbus_mv == 0U) {
            // Retry the measurement on the next control pass
            pos_ctrl.state = POS_STATE_IDLE;
            return;
        }
        // Positive sensor travel is opposite to the motor phase convention
        Stepper_StartMove(-STEPS_TO_SUBSTEPS(error), pos_ctrl.acceleration,
                          pos_ctrl.deceleration, pos_ctrl.max_speed, vbus_mv);
        if (Stepper_IsMoving()) {
            pos_ctrl.state = POS_STATE_MOVING;
        }
        else
        {
            // do nothing
        }
    }
    else
    {
        // do nothing
    }
}

void PositionControl_MoveToPosition(int32_t target_steps)
{
    if (!sensor_initialized || !pos_ctrl.pwm_valid) {
        return;
    }
    
    int32_t target = target_steps;
            
    if (target_steps < MIN_POSITION_STEPS) {
        target = MIN_POSITION_STEPS;
    }
    
    if (target_steps > MAX_POSITION_STEPS) {
        target = MAX_POSITION_STEPS;
    }
    
    pos_ctrl.target_position = target;
    
    pos_ctrl.trigger_pending = true;
    arrival_samples = 0U;
    pos_ctrl.fault_branch = 0U;
    pos_ctrl.fault_position = 0U;
    pos_ctrl.fault_origin = 0U;
    pos_ctrl.fault_corrections = 0U;
    pos_ctrl.last_recovery = POS_ERROR_NONE;
    pos_ctrl.recovery_count = 0U;
    pos_ctrl.error = POS_ERROR_NONE;
    pos_ctrl.state = POS_STATE_IDLE;
    Stepper_Stop();
}

bool PositionControl_RetryPosition(int32_t target_steps)
{
    uint16_t age = 0U;

    Stepper_Stop();
    uint8_t sreg = Critical_Enter();
    age = pwm_age_ticks;
    Critical_Exit(sreg);
    // Retry the requested target only with capture data no older than 3 ms
    if (!sensor_initialized || !pos_ctrl.pwm_valid || valid_pwm_frames < 3 ||
        age > 3U ||
        pos_ctrl.pwm_duty_permille < PWM_MIN_DUTY_PERMILLE - PWM_LIMIT_MARGIN_PERMILLE ||
        pos_ctrl.pwm_duty_permille > PWM_MAX_DUTY_PERMILLE + PWM_LIMIT_MARGIN_PERMILLE) {
        return (bool)false;
    }

    PositionControl_MoveToPosition(target_steps);
    return true;
}

position_state_t PositionControl_GetState(void)
{
    return pos_ctrl.state;
}

bool PositionControl_IsSensorReady(void)
{
    return sensor_initialized && pos_ctrl.pwm_valid && valid_pwm_frames >= 3;
}

int32_t PositionControl_GetPosition(void)
{
    return pos_ctrl.sensor_position;
}

// Called by TCB1 after a hardware frequency/pulse-width capture completes
void PositionControl_CaptureCallback(void)
{
    // Read CNT first (period), then CCMP 
    uint16_t captured_period = (uint16_t)TCB1.CNT;
    uint16_t captured_high = (uint16_t)TCB1.CCMP;
    bool overflow = ((bool)(TCB1.INTFLAGS & TCB_OVF_bm) != 0U);

    // Reading CCMP clears CAPT and prepares the next edge sequence
    if (overflow) {
        TCB1.INTFLAGS = (uint8_t)TCB_OVF_bm;
    }
    uint8_t sreg = Critical_Enter();
    pwm_period_ticks = captured_period;
    pwm_high_ticks = captured_high;
    pwm_capture_overflow = overflow;
    pwm_capture_ready = true;
    pwm_age_ticks = 0U;
    Critical_Exit(sreg);
}

void PositionControl_TimeTick(void)
{
    // RTC tick ages missing feedback and detects long periods without travel
    if (pwm_age_ticks < PWM_TIMEOUT_TICKS) {
        pwm_age_ticks++;
    }
    if (progress_ticks < PROGRESS_TIMEOUT_TICKS) {
        progress_ticks++;
    }
}
