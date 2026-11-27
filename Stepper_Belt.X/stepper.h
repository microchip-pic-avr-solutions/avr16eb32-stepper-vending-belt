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

#ifndef STEPPER_H
#define STEPPER_H


#include <stdint.h>
#include <stdbool.h>
#include <avr/io.h>
#include "mcc_generated_files/adc/adc_types.h"


// Signed microstep count passed to the low-level motor move routine
typedef int32_t                     stepper_position_t;

// ADC channel connected to the board's VBUS divider
#define VBUS_ADC                    ADC_MUXPOS_AIN18_gc

// Motor parameters used by the voltage-compensation and speed conversions
#define R                           2.4                 // Motor Windings Resistance  [ohm] 
#define I_OUT                       100                 // Motor Output Current Limit [mA] 
#define STEP_SIZE                   1.8                 // Motor degrees / full-step 
#define KV                          5.6                 // Proportionality constant for BEMF compensation 1.0 ... 10.0 
#define RELEASE_IN_IDLE             true                // True: for power savings, the current through the coils is stopped


// Select the desired stepping mode(only one of them) 
//#define STEPPING_MODE FULL_STEP
//#define STEPPING_MODE HALF_STEP
#define STEPPING_MODE               MICRO_STEP


// Board VBUS divider and ADC reference calibration
#define K_VBUS                      11.0                   // Board voltage divider ratio 
#define ADC_VREF                    5.00                   // ADC Voltage Reference 

// Compile-time drive modes used to select the phase sequence and scale factor
#define HALF_STEP                   1
#define FULL_STEP                   2
#define MICRO_STEP                  3

// Select one drive mode above; K_MODE converts full steps to phase substeps
#if STEPPING_MODE ==                FULL_STEP
#define K_MODE                      1
#define STRING                      "Full-Step"
#endif 

#if STEPPING_MODE ==                HALF_STEP
#define K_MODE                      2
#define STRING                      "Half-Step"
#endif 

#if STEPPING_MODE ==                MICRO_STEP
#define K_MODE                      32.0
#define STRING                      "Microstep"
#endif 


// TCE0 overflow interval used by the software motion-profile update
#define TICK_INTERVAL   50.0        // Microseconds 


// Convert motor speed in degrees/second to the fixed-point step-rate format
#define DEGPS_TO_U16(dps)           ({uint16_t retval; float tmp = ((float)(dps) * 65536.0 * TICK_INTERVAL * K_MODE) / (STEP_SIZE * 1000000.0) + 0.5; retval = (uint16_t)tmp; retval;})

// Convert a fixed-point step-rate value back to degrees/second
#define U16_TO_DEGPS(u16)           (float)((STEP_SIZE * (float)(u16) * 1000000.0) / (65536.0 * TICK_INTERVAL * K_MODE))

// TCE0 amplitude scaling is limited to the top half of the UQ1.15 range
#define  SPEED_LIMIT(SPEED_U16)     (uint16_t)(((SPEED_U16) > 32768U) ? (32768U) : (SPEED_U16))

// Convert calibrated position steps to motor microsteps and back
#define STEPS_TO_SUBSTEPS(STEPS)    ({stepper_position_t retval; float tmp = (float)(STEPS)*(float)K_MODE; retval = (stepper_position_t)tmp; retval;})
#define SUBSTEPS_TO_STEPS(SUBST)    ((float)(SUBST)/(float)K_MODE)


// Start a signed microstep move using rates in the internal fixed-point format
void                                Stepper_StartMove(stepper_position_t steps,
                                                       uint16_t acceleration,
                                                       uint16_t deceleration,
                                                       uint16_t speed_limit,
                                                       uint16_t vbus_mv);
// Consume elapsed TCE0 ticks and advance the acceleration/deceleration profile
bool                                Stepper_Update(void);
// Stop stepping and clear all four phase compare outputs
void                                Stepper_Stop(void);
// Query whether a commanded step sequence is active
bool                                Stepper_IsMoving(void);
// TCE0 overflow callback; records one elapsed motion-profile tick
void                                Stepper_TimeTick(void);
// Initialize stepper software state and TCE0 amplitude/compare outputs
void                                Stepper_Init(void);
// Measure the selected ADC channel's bus voltage in millivolts
uint16_t                            Stepper_GetVBus(adc_channel_t channel);

#endif /*  STEPPER_H  */
