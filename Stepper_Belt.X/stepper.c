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

#include <stdbool.h>
#include <stdint.h>
#include "mcc_generated_files/system/clock.h"
#include "util/delay.h"
#include "mcc_generated_files/timer/tce0.h"
#include "mcc_generated_files/adc/adc0.h"
#include "mcc_generated_files/system/pins.h"
#include "stepper.h"
#include "critical.h"

static inline uint16_t AmpToU16(float amplitude);

#define V_OUT                       (R)*(I_OUT)  // Output Voltage [mV] 
#define K_COMP                      (1000000000.0 * (float)KV/(float)K_MODE)
#define DRIVE_FULL                  AmpToU16(1.0)
#define DRIVE_HALF                  AmpToU16(0.707)
#define DRIVE_ZERO                  AmpToU16(0.0)

// Pending TCE0 ticks are accumulated in the ISR and consumed by Stepper_Update
static volatile uint8_t pending_ticks;
static uint16_t actual_speed;
static uint16_t acceleration_rate, deceleration_rate, speed_limit_value;
static uint16_t amplitude_value;
static uint32_t compensation_value, steps_to_go, steps_until_stop;
static bool move_direction, moving;

//Sinusoidal 32 points LUT
#if STEPPING_MODE == MICRO_STEP
static const uint16_t sine_lookup_table[32] = 
{
    804U,   //AmpToU16(0.024541229),
    2411U,  //AmpToU16(0.073564564),
    4011U,  //AmpToU16(0.122410675),
    5602U,  //AmpToU16(0.170961889),
    7180U,  //AmpToU16(0.21910124),
    8740U,  //AmpToU16(0.266712757),
    10279U, //AmpToU16(0.31368174),
    11793U, //AmpToU16(0.359895037),
    13279U, //AmpToU16(0.405241314),
    14733U, //AmpToU16(0.44961133),
    16151U, //AmpToU16(0.492898192),
    17531U, //AmpToU16(0.53499762),
    18868U, //AmpToU16(0.575808191),
    20160U, //AmpToU16(0.615231591),
    21403U, //AmpToU16(0.653172843),
    22595U, //AmpToU16(0.689540545),
    23732U, //AmpToU16(0.724247083),
    24812U, //AmpToU16(0.757208847),
    25833U, //AmpToU16(0.788346428),
    26791U, //AmpToU16(0.817584813),
    27684U, //AmpToU16(0.844853565),
    28511U, //AmpToU16(0.870086991),
    29269U, //AmpToU16(0.893224301),
    29957U, //AmpToU16(0.914209756),
    30572U, //AmpToU16(0.932992799),
    31114U, //AmpToU16(0.949528181),
    31581U, //AmpToU16(0.963776066),
    31972U, //AmpToU16(0.97570213),
    32286U, //AmpToU16(0.985277642),
    32522U, //AmpToU16(0.992479535),
    32679U, //AmpToU16(0.997290457),
    32758U  //AmpToU16(0.999698819)
};
#else // STEPPING_MODE 
typedef enum
{
    CW_STEP_0 =   0,
    CW_STEP_45 =  1,
    CW_STEP_90 =  2,
    CW_STEP_135 = 3,
    CW_STEP_180 = 4,
    CW_STEP_225 = 5,
    CW_STEP_270 = 6,
    CW_STEP_315 = 7,
    
    
    CCW_STEP_0 =    8,
    CCW_STEP_45 =   9,
    CCW_STEP_90 =  10,
    CCW_STEP_135 = 11,
    CCW_STEP_180 = 12,
    CCW_STEP_225 = 13,
    CCW_STEP_270 = 14,
    CCW_STEP_315 = 15
} step_t;
#endif // STEPPING_MODE  

// Doesn't reset the counter
#define NO_CMD      false

// Reset the counter 
#define RESET_CMD   true

/* This function sets the amplitude of the sine wave signals, and thus the scaling values of duty cycle in U.Q.1.15 format, ranging from 0 to 1.00 
 * Duty cycle scaling is done in hardware using the hardware accelerator of TCE.*/
static inline uint16_t AmpToU16(float amplitude)
{
    float tmp;
    uint16_t retval;

    tmp = (32768.0 * amplitude) + 0.5;
    retval = (uint16_t)tmp;

    return retval;
}

// This function returns true if the delay for the next step expired 
static inline uint8_t CheckSteps(bool reset_cmd, uint16_t speed)
{
    static uint16_t counter = 0U;
    uint16_t pre_counter = 0U;
    uint8_t retVal = 0U;
    
    if (reset_cmd == RESET_CMD) {
        counter = 0U;
        retVal = 0U;
    } else {
        pre_counter = counter;
        counter += speed;
        
        // Overflow check
        if (counter < pre_counter) {
            retVal = 1U;
        } else {
            retVal = 0U;
        }
    }
    return retVal;
}

// If parameter direction is True means that motor will spin in CCW
static void StepAdvance(bool direction)
{  
    uint16_t a = 0U;
    uint16_t b = 0U;
    uint16_t c = 0U;
    uint16_t d = 0U;

#if STEPPING_MODE == FULL_STEP    
    static step_t step = 0U;
    
    step &= 7U;
        if (direction) {
            step |= 8U;
        }

    switch(step)
    {
        case CW_STEP_270:   a = DRIVE_FULL; b = DRIVE_ZERO; c = DRIVE_ZERO; d = DRIVE_FULL; step = CW_STEP_180;     break;
        case CW_STEP_180:   a = DRIVE_FULL; b = DRIVE_ZERO; c = DRIVE_FULL; d = DRIVE_ZERO; step = CW_STEP_90;      break;
        case CW_STEP_90:    a = DRIVE_ZERO; b = DRIVE_FULL; c = DRIVE_FULL; d = DRIVE_ZERO; step = 0;               break;
        case CW_STEP_0:     a = DRIVE_ZERO; b = DRIVE_FULL; c = DRIVE_ZERO; d = DRIVE_FULL; step = CW_STEP_270;     break;

        case CCW_STEP_0:    a = DRIVE_ZERO; b = DRIVE_FULL; c = DRIVE_ZERO; d = DRIVE_FULL; step = CCW_STEP_90;     break;                  
        case CCW_STEP_90:   a = DRIVE_ZERO; b = DRIVE_FULL; c = DRIVE_FULL; d = DRIVE_ZERO; step = CCW_STEP_180;    break;
        case CCW_STEP_180:  a = DRIVE_FULL; b = DRIVE_ZERO; c = DRIVE_FULL; d = DRIVE_ZERO; step = CCW_STEP_270;    break;
        case CCW_STEP_270:  a = DRIVE_FULL; b = DRIVE_ZERO; c = DRIVE_ZERO; d = DRIVE_FULL; step = CCW_STEP_0;      break;

        default:            a = DRIVE_ZERO; b = DRIVE_ZERO; c = DRIVE_ZERO; d = DRIVE_ZERO; step = CW_STEP_0;       break; 
    }   
#endif // STEPPING_MODE==FULL_STEP 

#if STEPPING_MODE == HALF_STEP
    static step_t step = 0U;
    
    step &= 7U;
        if (direction) {
            step |= 8U;
        }
    
    switch(step)
    {
        case CW_STEP_315:  a = DRIVE_ZERO; b = DRIVE_HALF; c = DRIVE_ZERO; d = DRIVE_HALF; step = CW_STEP_270;      break;  
        case CW_STEP_270:  a = DRIVE_ZERO; b = DRIVE_ZERO; c = DRIVE_ZERO; d = DRIVE_FULL; step = CW_STEP_225;      break;
        case CW_STEP_225:  a = DRIVE_HALF; b = DRIVE_ZERO; c = DRIVE_ZERO; d = DRIVE_HALF; step = CW_STEP_180;      break;
        case CW_STEP_180:  a = DRIVE_FULL; b = DRIVE_ZERO; c = DRIVE_ZERO; d = DRIVE_ZERO; step = CW_STEP_135;      break;
        case CW_STEP_135:  a = DRIVE_HALF; b = DRIVE_ZERO; c = DRIVE_HALF; d = DRIVE_ZERO; step = CW_STEP_90;       break;
        case CW_STEP_90:   a = DRIVE_ZERO; b = DRIVE_ZERO; c = DRIVE_FULL; d = DRIVE_ZERO; step = CW_STEP_45;       break;
        case CW_STEP_45:   a = DRIVE_ZERO; b = DRIVE_HALF; c = DRIVE_HALF; d = DRIVE_ZERO; step = CW_STEP_0;        break;
        case CW_STEP_0:    a = DRIVE_ZERO; b = DRIVE_FULL; c = DRIVE_ZERO; d = DRIVE_ZERO; step = CW_STEP_315;      break;  
        
        case CCW_STEP_0:   a = DRIVE_ZERO; b = DRIVE_FULL; c = DRIVE_ZERO; d = DRIVE_ZERO; step = CCW_STEP_45;      break;                  
        case CCW_STEP_45:  a = DRIVE_ZERO; b = DRIVE_HALF; c = DRIVE_HALF; d = DRIVE_ZERO; step = CCW_STEP_90;      break;
        case CCW_STEP_90:  a = DRIVE_ZERO; b = DRIVE_ZERO; c = DRIVE_FULL; d = DRIVE_ZERO; step = CCW_STEP_135;     break;
        case CCW_STEP_135: a = DRIVE_HALF; b = DRIVE_ZERO; c = DRIVE_HALF; d = DRIVE_ZERO; step = CCW_STEP_180;     break;
        case CCW_STEP_180: a = DRIVE_FULL; b = DRIVE_ZERO; c = DRIVE_ZERO; d = DRIVE_ZERO; step = CCW_STEP_225;     break;                  
        case CCW_STEP_225: a = DRIVE_HALF; b = DRIVE_ZERO; c = DRIVE_ZERO; d = DRIVE_HALF; step = CCW_STEP_270;     break;
        case CCW_STEP_270: a = DRIVE_ZERO; b = DRIVE_ZERO; c = DRIVE_ZERO; d = DRIVE_FULL; step = CCW_STEP_315;     break;
        case CCW_STEP_315: a = DRIVE_ZERO; b = DRIVE_HALF; c = DRIVE_ZERO; d = DRIVE_HALF; step = CCW_STEP_0;       break;
        
        default:           a = DRIVE_ZERO; b = DRIVE_ZERO; c = DRIVE_ZERO; d = DRIVE_ZERO; step = CW_STEP_0;        break;               
    }    
#endif // STEPPING_MODE==HALF_STEP 
    
#if STEPPING_MODE == MICRO_STEP
    static uint8_t step = 0U;
    uint8_t x = (uint8_t)(step & 0x60U);
    x |= (direction == true) ? 1U : 0U;
       
    switch(x)
    {
        /* CW */
        case 0x00:  a = 0U;
                    b = sine_lookup_table[31U - (uint8_t)(step & 0x1FU)];
                    c = 0U;
                    d = sine_lookup_table[step & 0x1FU];;
                    break;
        case 0x20: 
                    a = sine_lookup_table[step & 0x1FU];
                    b = 0U;
                    c = 0U;
                    d = sine_lookup_table[31U - (uint8_t)(step & 0x1FU)];
                    break;
        case 0x40:            
                    a = sine_lookup_table[31U - (uint8_t)(step & 0x1FU)];
                    b = 0U;
                    c = sine_lookup_table[step & 0x1FU];;
                    d = 0U;
                    break;     
        case 0x60: 
                    a = 0U;
                    b = sine_lookup_table[step & 0x1FU];
                    c = sine_lookup_table[31U - (uint8_t)(step & 0x1FU)];
                    d = 0U;                  
                    break;
        
        /* CCW */
        case 0x01: 
                    a = 0U;
                    b = sine_lookup_table[31U - (uint8_t)(step & 0x1FU)];
                    c = sine_lookup_table[step & 0x1FU];
                    d = 0U;                  
                    break;
        case 0x21: 
                    a = sine_lookup_table[step & 0x1FU];
                    b = 0U;
                    c = sine_lookup_table[31U - (uint8_t)(step & 0x1FU)];
                    d = 0U;          
                    break;
        case 0x41: 
                    a = sine_lookup_table[31U - (uint8_t)(step & 0x1FU)];
                    b = 0U;
                    c = 0U;
                    d = sine_lookup_table[step & 0x1FU];            
                    break;
        case 0x61:           
                    a = 0U;
                    b = sine_lookup_table[step & 0x1FU];
                    c = 0U;
                    d = sine_lookup_table[31U - (uint8_t)(step & 0x1FU)];            
                    break;
                    
        default:   a = 0U; b = 0U; c = 0U; d = 0U; break;           
    }
    step++; step &= 0x7FU;
#endif // STEPPING_MODE == MICRO_STEP 
    TCE0_CompareAllChannelsBufferedSet(a, b, c, d);
}

// This function is registered as a callback and must be called once in 50 us
void Stepper_TimeTick(void)
{
    if (pending_ticks < UINT8_MAX) {
        pending_ticks++;
    }
}

void Stepper_Init(void)
{
    pending_ticks = 0U;
    actual_speed = 0U;
    acceleration_rate = 0U;
    deceleration_rate = 0U; 
    speed_limit_value = 0U;
    amplitude_value = 0U;
    compensation_value = 0UL;
    steps_to_go = 0UL;
    steps_until_stop = 0UL;
    move_direction = false;
    moving = false;
    // Enable hardware scaling accelerator after initialization 
    TCE0_ScaleEnable(true);
    TCE0_AmplitudeSet(DRIVE_ZERO);
    TCE0_CompareAllChannelsBufferedSet(DRIVE_ZERO, DRIVE_ZERO, DRIVE_ZERO, DRIVE_ZERO);
}

static inline void AmplitudeSet(uint16_t amplitude)
{
    uint16_t set_amplitude = 0U;
    if(amplitude > 32768U)
    {
        set_amplitude = 32768U;
    }
    else
    {
        set_amplitude = amplitude;
    }
    TCE0_AmplitudeSet(set_amplitude);
}

void Stepper_Stop(void)
{
    moving = (bool)0U;
    actual_speed = 0U;
    AmplitudeSet(DRIVE_ZERO);
    TCE0_CompareAllChannelsBufferedSet(DRIVE_ZERO, DRIVE_ZERO, DRIVE_ZERO, DRIVE_ZERO);
}

bool Stepper_IsMoving(void)
{
    return moving;
}

void Stepper_StartMove(stepper_position_t steps, uint16_t acceleration, uint16_t deceleration, uint16_t speed_limit, uint16_t vbus_mv)
{
    uint64_t sq_speed_limit = 0ULL;
    uint64_t sq_speed_top = 0ULL;

    Stepper_Stop();
    if (steps == 0 || acceleration == 0U || deceleration == 0U || speed_limit == 0U || vbus_mv == 0U) {
        return;
    }

    acceleration_rate = acceleration;
    deceleration_rate = deceleration;
    speed_limit_value = speed_limit;

    // Preparing the computations 
    if(vbus_mv <= (uint16_t)V_OUT)
    {
        amplitude_value = AmpToU16(1.0);
        compensation_value = AmpToU16(1.0);
    }
    else
    {
        float tmp = V_OUT / (float)vbus_mv;
        amplitude_value = AmpToU16(tmp);
        tmp = K_COMP / (float)vbus_mv;
        compensation_value = (uint32_t)tmp;
    }

    if(steps < 0)
    {
        move_direction = true;
        int32_t tmp = -(steps + 1);
        steps_to_go = (uint32_t)tmp;
        steps_to_go += 1UL;
    }
    else
    {
        move_direction = false;
        steps_to_go = (uint32_t)steps;
    }

    // Select trapezoidal or triangular ramp from available distance and rate
    sq_speed_limit = (uint64_t)speed_limit * (uint64_t)speed_limit;
    sq_speed_top = 2U * (uint64_t)acceleration * (uint64_t)deceleration * (uint64_t)steps_to_go * 65536U / ((uint64_t)acceleration + (uint64_t)deceleration);

    if (sq_speed_top > sq_speed_limit) {
        // Trapezoidal profile: acceleration, constant speed, deceleration 
        uint64_t tmp = sq_speed_limit /(2ULL * 65536ULL * (uint64_t)deceleration);
        steps_until_stop = (uint32_t)tmp;
    } else {
        // Triangular profile: acceleration, deceleration 
        steps_until_stop = (uint32_t)(acceleration * steps_to_go / ((uint32_t)acceleration + (uint32_t)deceleration));
    }

    uint8_t check_steps = CheckSteps(RESET_CMD, 0U);
    (void)check_steps;
    uint8_t sreg = Critical_Enter();
    pending_ticks = 0U;
    Critical_Exit(sreg);
    moving = true;
    AmplitudeSet(amplitude_value);
}

bool Stepper_Update(void)
{
    uint8_t ticks;
    uint8_t batch;
    if (!moving) {
        return true;
    }
    // Consume a bounded batch so late main-loop work cannot starve feedback
    uint8_t sreg = Critical_Enter();
    ticks = pending_ticks;
    batch = (ticks > 32U) ? 32U : ticks;
    pending_ticks = (uint8_t)(pending_ticks - batch);
    Critical_Exit(sreg);
    if (ticks == UINT8_MAX) {
        Stepper_Stop();
        return (bool)0U;
    }

    // Catch up on elapsed 50-us ticks without blocking sensor polling indefinitely
    while (batch > 0U && moving) {
        batch--;
    if(steps_to_go > steps_until_stop)
    {
        if(acceleration_rate < speed_limit_value &&
           actual_speed < (speed_limit_value - acceleration_rate))
        {
            actual_speed += acceleration_rate;
        }
        else if (actual_speed < speed_limit_value) {
            actual_speed++;
        }
        else
        {
            // do nothing
        }
    }
    else
    {
        if(actual_speed > deceleration_rate)
        {
            actual_speed -= deceleration_rate;
        }
        else if (actual_speed > 1U) {
            actual_speed--;
        }
        else
        {
            // do nothing
        }
    }
    AmplitudeSet(amplitude_value + (uint16_t)((compensation_value * (uint32_t)actual_speed) >> 16));
    if(CheckSteps(NO_CMD, actual_speed) == 1)
    {
        if(steps_to_go > 0U)
        {
            steps_to_go--;
        }
        else
        {
            // do nothing
        }
        StepAdvance(move_direction);
        if (steps_to_go == 0U) {
            Stepper_Stop();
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
    return true;
}

uint16_t Stepper_GetVBus(adc_channel_t channel)
{
    uint8_t attempts;
    uint16_t vbus_mv;
    
    // Start a fresh sample and bound the wait in case ADC completion stalls
    ADC0_ChannelSelect(channel);
    ADC0_ResultReadyInterruptFlagClear();
    ADC0_ConversionStart();
    // The ADC is free-running, so ADCBUSY may remain set across samples
    // Wait for a fresh result instead of polling conversion-busy
    for (attempts = 0U; attempts < 100U && !ADC0_IsResultReadyInterruptFlagSet(); attempts++) {
        _delay_us(10.0);
    }
    if (!ADC0_IsResultReadyInterruptFlagSet()) {
        return 0U;
    }
    
    float tmp = K_VBUS * ADC_VREF * (float)ADC0_ConversionResultGet() / 65.536;
    vbus_mv = (uint16_t)tmp;
    
    return vbus_mv;
}
