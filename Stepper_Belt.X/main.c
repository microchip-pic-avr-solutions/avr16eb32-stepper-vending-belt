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

#include "mcc_generated_files/system/system.h"
#include "stepper.h"
#include "position_control.h"
#include "button.h"
#include "critical.h"


// Application states
typedef enum
{
    STATE_WAIT_SENSOR = 0,
    STATE_SEEK_MIDPOINT,
    STATE_WAIT_FIRST_PRESS,
    STATE_SEEK_ZERO,
    STATE_WAIT_NEXT_PRESS,
    STATE_SEEK_INCREMENT,
    STATE_FAULT,
} appState_t;


static appState_t appState;

// Button status
static volatile button_state_t userButton2Status;

static uint32_t AbsoluteDifferenceInt32(int32_t lhs, int32_t rhs)
{
    if (lhs >= rhs) {
        return (uint32_t)lhs - (uint32_t)rhs;
    }

    return (uint32_t)rhs - (uint32_t)lhs;
}

static bool PositionReached(int32_t target)
{
    return PositionControl_GetState() == POS_STATE_ARRIVED ||
           (PositionControl_IsSensorReady() &&
            PositionControl_GetState() == POS_STATE_IDLE &&
            AbsoluteDifferenceInt32(PositionControl_GetPosition(), target) <=
                (uint32_t)POSITION_TOLERANCE_STEPS);
}

static bool ButtonPressReady(button_state_t event, bool *prepared)
{
    // Ignore held-at-entry presses; prepare after release and accept the next event
    if (!Button2IsPressed() && event == BUTTON_IDLE) {
        *prepared = true;
    } else if (*prepared &&
               (event == BUTTON_SHORT_PRESS || event == BUTTON_LONG_PRESS)) {
        *prepared = false;
        return true;
    }
    return false;
}

static void UserButtonsGetStatus(void)
{
    // Keep slow periodic work in the RTC tick; only publish button events here
    button_state_t event = Button2GetStatus();
    PositionControl_TimeTick();
    if (event != BUTTON_IDLE) {
        userButton2Status = event;
    }
}

static void App_ProcessState(button_state_t button_event, bool *startup_retry_pending)
{
    static int32_t next_position = MIN_POSITION_STEPS;
    static bool fault_recovery = false;
    static bool next_press = false;

    // Presses while seeking are ignored; each completed move waits for release/new press
    switch(appState)
    {
        case STATE_WAIT_SENSOR:
            if (PositionControl_IsSensorReady() &&
                PositionControl_GetState() == POS_STATE_IDLE) {
                next_position = MAX_POSITION_STEPS / 2;
                PositionControl_MoveToPosition(next_position);
                appState = STATE_SEEK_MIDPOINT;
            } else if (PositionControl_GetState() == POS_STATE_ERROR) {
                fault_recovery = false;
                appState = STATE_FAULT;
            }
            else
            {
                // do nothing
            }
            break;

        case STATE_SEEK_MIDPOINT:
        case STATE_SEEK_INCREMENT:
            if (PositionReached(next_position)) {
                if (appState == STATE_SEEK_MIDPOINT) {
                    *startup_retry_pending = false;
                    appState = STATE_WAIT_FIRST_PRESS;
                } else {
                    appState = STATE_WAIT_NEXT_PRESS;
                }
                next_press = false;
            } else if (PositionControl_GetState() == POS_STATE_ERROR) {
                fault_recovery = false;
                appState = STATE_FAULT;
            }
            else
            {
                // do nothing
            }
            break;

        case STATE_WAIT_FIRST_PRESS:
            if (PositionControl_GetState() == POS_STATE_ERROR) {
                fault_recovery = false;
                appState = STATE_FAULT;
            } else if (ButtonPressReady(button_event, &next_press)) {
                next_position = MIN_POSITION_STEPS;
                PositionControl_MoveToPosition(next_position);
                appState = STATE_SEEK_ZERO;
            }
            else
            {
                // do nothing
            }
            break;

        case STATE_SEEK_ZERO:
            if (PositionReached(MIN_POSITION_STEPS)) {
                next_position = MIN_POSITION_STEPS;
                next_press = false;
                appState = STATE_WAIT_NEXT_PRESS;
            } else if (PositionControl_GetState() == POS_STATE_ERROR) {
                fault_recovery = false;
                appState = STATE_FAULT;
            }
            else
            {
                // do nothing
            }
            break;

        case STATE_WAIT_NEXT_PRESS:
            if (PositionControl_GetState() == POS_STATE_ERROR) {
                fault_recovery = false;
                appState = STATE_FAULT;
            } else if (ButtonPressReady(button_event, &next_press)) {
                if (next_position >= MAX_POSITION_STEPS) {
                    PositionControl_MoveToPosition(MIN_POSITION_STEPS);
                    next_position = MIN_POSITION_STEPS;
                    appState = STATE_SEEK_ZERO;
                } else {
                    next_position += BUTTON_TRAVEL_STEPS;
                    if (next_position > MAX_POSITION_STEPS) {
                        next_position = MAX_POSITION_STEPS;
                    }
                    PositionControl_MoveToPosition(next_position);
                    appState = STATE_SEEK_INCREMENT;
                }
            }
            else
            {
                // do nothing
            }
            break;

        case STATE_FAULT:
            // A fresh press after release retries the midpoint once
            Stepper_Stop();
            if (*startup_retry_pending && Button2IsPhysicallyPressed()) {
                *startup_retry_pending = false;
                if (PositionControl_RetryPosition(MAX_POSITION_STEPS / 2)) {
                    next_position = MIN_POSITION_STEPS;
                    appState = STATE_SEEK_MIDPOINT;
                }
            } else if (!Button2IsPressed() && button_event == BUTTON_IDLE) {
                *startup_retry_pending = false;
                fault_recovery = true;
            }
            else
            {
                // do nothing
            }
            if (fault_recovery &&
                (button_event == BUTTON_SHORT_PRESS || button_event == BUTTON_LONG_PRESS)) {
                fault_recovery = false;
                if (PositionControl_RetryPosition(MAX_POSITION_STEPS / 2)) {
                    next_position = MIN_POSITION_STEPS;
                    appState = STATE_SEEK_MIDPOINT;
                }
            }
            break;

        default: // do nothing
            break;
    }
}

int main(void)
{
    // System initialize 
    SYSTEM_Initialize();
    Stepper_Init();
    TCE0_OverflowCallbackRegister(&Stepper_TimeTick);
    TCB1_CaptureCallbackRegister(&PositionControl_CaptureCallback);
    PositionControl_Init();
    RTC_SetOVFIsrCallback(&UserButtonsGetStatus);
    appState = STATE_WAIT_SENSOR;

    bool startup_retry_pending = Button2IsPhysicallyPressed();

    while(1)
    {
        button_state_t button_event;
        // Take and clear the ISR-produced event as one indivisible operation
        uint8_t sreg = Critical_Enter();
        button_event = (button_state_t)userButton2Status;
        userButton2Status = (uint8_t)BUTTON_IDLE;
        Critical_Exit(sreg);

        // Update feedback/control before making application state transitions
        PositionControl_Update();
        App_ProcessState(button_event, &startup_retry_pending);
    }
}
