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

#ifndef POSITION_CONTROL_H
#define POSITION_CONTROL_H

#include <stdint.h>
#include <stdbool.h>

/*============================================================================
 * POSITION CONTROL CONFIGURATION
 *============================================================================*/

// PWM feedback limits; TCB1 runs at F_CPU/2 and has a 16-bit counter
#define PWM_MIN_FREQ_HZ             160U     // Lower bound imposed by capture counter range 
#define PWM_MAX_FREQ_HZ             1000U    // Higher bound based on inductive sensor specs
#define PWM_MIN_DUTY_PERMILLE       100U     // 10% duty maps to the minimum position 
#define PWM_MAX_DUTY_PERMILLE       900U     // 90% duty maps to the maximum position 
#define PWM_LIMIT_MARGIN_PERMILLE   2U       // Allow capture quantization near travel limits 
#define PWM_TIMEOUT_TICKS           20U      // Invalidate feedback after 20 nominal 1 ms ticks 
#define PROGRESS_TIMEOUT_TICKS      2000U    // Check for progress after 2 nominal seconds 
#define MIN_PROGRESS_STEPS          3        // Minimum sensor travel to count as motion progress 
#define WRONG_WAY_STEPS             300U     // Ignore small reversals below 12 mm 
#define WRONG_WAY_CONFIRMATION_FRAMES 3U     // Require consecutive fresh PWM frames 

// Calibrated belt travel used to convert sensor duty to position steps
#define MAX_TRAVEL_MM               100U     // Mechanical travel represented by the sensor range 
#define STEPS_PER_MM                25U      // Calibrated position steps per millimetre 
#define MAX_POSITION_STEPS          ((int32_t)MAX_TRAVEL_MM * STEPS_PER_MM)
#define MIN_POSITION_STEPS          0U

// Each accepted button press advances one segment of belt travel
#define BUTTON_TRAVEL_MM            10U
#define BUTTON_TRAVEL_STEPS          ((int32_t)BUTTON_TRAVEL_MM * STEPS_PER_MM)

// Bound automatic corrections before motion enters the fault state
#define MAX_RECOVERY_ATTEMPTS        8U
#define SENSOR_FILTER_DIVISOR        4U      // One-quarter of the remaining position error per frame 

// Settling, arrival, and retry acceptance windows
#define POSITION_TOLERANCE_STEPS    200U     // 8 mm settled/retry window 
#define POSITION_ARRIVED_STEPS      125U     // 5 mm arrival window 
#define POSITION_ARRIVAL_SAMPLES    3U       // Require three fresh periods inside arrival window 

// Default motor motion-profile parameters
#define DEFAULT_MAX_SPEED_DPS       1800U    // Default max speed [deg/s] 
#define DEFAULT_ACCEL_DPS2          300U     // Default acceleration [deg/s^2] 
#define DEFAULT_DECEL_DPS2          300U     // Default deceleration [deg/s^2] 

/*============================================================================
 * TYPE DEFINITIONS
 *============================================================================*/

// Position-control state reported to the application state machine
typedef enum {
    POS_STATE_IDLE = 0,         // Waiting for trigger 
    POS_STATE_MOVING,           // Moving to target 
    POS_STATE_ARRIVED,          // At target position 
    POS_STATE_ERROR             // Error condition 
} position_state_t;

// Diagnostic reason for the most recent terminal motion fault
typedef enum {
    POS_ERROR_NONE = 0,
    POS_ERROR_LIMIT_MIN,        // Hit minimum position limit 
    POS_ERROR_LIMIT_MAX,        // Hit maximum position limit 
    POS_ERROR_TIMEOUT,          // Move took too long 
    POS_ERROR_STALL,            // Motor stalled (no progress) 
    POS_ERROR_PWM_INVALID,      // PWM input out of range 
    POS_ERROR_VBUS_INVALID,     // No valid bus measurement at move start 
    POS_ERROR_WRONG_DIRECTION,  // Sensor moves away from the target 
    POS_ERROR_OVERSHOOT         // Crossed target outside arrival window 
} position_error_t;

// Live controller state and latest sensor/motion diagnostics
typedef struct {
    // Current state 
    position_state_t state;
    position_error_t error;

    // Positions (in calibrated sensor-coordinate steps) 
    int32_t current_position;   // Sensor position when the move was started 
    int32_t target_position;    // Where we want to go 
    int32_t sensor_position;    // Position from PWM sensor 

    // PWM input 
    uint16_t pwm_duty_permille; // Measured duty cycle in 0.1% units 
    uint16_t pwm_period_us;     // Measured period in microseconds 
    bool pwm_valid;             // True if PWM signal is valid 

    // Motion profile 
    uint16_t max_speed;         // Maximum speed (internal units) 
    uint16_t acceleration;      // Acceleration rate 
    uint16_t deceleration;      // Deceleration rate 

    // Trigger 
    bool trigger_pending;       // Go-to-position command received 
    uint16_t fault_position;    // Sensor position at the first/latest recovery 
    uint16_t fault_origin;      // Move segment start for the recovery 
    uint8_t fault_branch;       // 1 = in-motion progress, 2 = segment end, 3 = recovery 
    uint8_t fault_corrections;  // Number of completed automatic corrections 
    position_error_t last_recovery; // Reason for the most recent correction 
    uint8_t recovery_count;     // Corrections used for the current requested move 
} position_control_t;

/*============================================================================
 * FUNCTION PROTOTYPES
 *============================================================================*/

// Initialize controller state and route PF1 PWM events to TCB1 capture
void PositionControl_Init(void);
// Process new PWM captures and advance the requested move 
void PositionControl_Update(void);
// Request an absolute sensor-coordinate target
void PositionControl_MoveToPosition(int32_t target_steps);
// Retry a target only when feedback is valid, recent, and within endpoint margins
bool PositionControl_RetryPosition(int32_t target_steps);
// Read the controller state for application sequencing
position_state_t PositionControl_GetState(void);
// True after valid PWM initialization and while feedback remains valid
bool PositionControl_IsSensorReady(void);
// Return the latest filtered sensor position in calibrated position steps
int32_t PositionControl_GetPosition(void);
// TCB1 ISR callback: copy period/high-time capture 
void PositionControl_CaptureCallback(void);
// Called from the RTC tick to age PWM feedback and motion-progress timers
void PositionControl_TimeTick(void);

#endif // POSITION_CONTROL_H 
