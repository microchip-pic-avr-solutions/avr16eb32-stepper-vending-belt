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

#include <stdint.h>
#include <stdbool.h>
#include "mcc_generated_files/system/pins.h"
#include "button.h"

static volatile bool button2_debounced_state = false;


// Called from the RTC ISR at BUTTON_TIME_STEP intervals
button_state_t Button2GetStatus(void)
{
    button_state_t retVal = BUTTON_IDLE;
    static uint8_t db_counter = 0U;
    static uint16_t len_counter = 0U;
    static bool long_detected = false;

    bool actual_state = ((uint8_t)USERSW2_GetValue() == (uint8_t)BUTTON_ACTIVE); // true=pressed, false=not pressed 

    // Saturate the hold timer and report a long press once per hold
    if (button2_debounced_state) {
        if (len_counter < (uint16_t)(BUTTON_TIME_LONG / BUTTON_TIME_STEP)) {
            len_counter++;
        }
        if (!long_detected &&
            len_counter >= (uint16_t)(BUTTON_TIME_LONG / BUTTON_TIME_STEP)) {
            retVal = BUTTON_LONG_PRESS;
            long_detected = true;
        }
    }

    // Accept a changed level only after the configured stable-sample count
    if (actual_state != button2_debounced_state) {
        if (db_counter < (uint8_t)(BUTTON_DEBOUNCE_TIME / BUTTON_TIME_STEP)) {
            db_counter++;
        }
        if (db_counter >= (uint8_t)(BUTTON_DEBOUNCE_TIME / BUTTON_TIME_STEP)) {
            button2_debounced_state = actual_state;
            db_counter = 0U;
            len_counter = 0U;
            if (!button2_debounced_state) { // button release 
                if (!long_detected) {
                    retVal = BUTTON_SHORT_PRESS;
                }
                long_detected = false;
            }
        }
    } else {
        db_counter = 0U;
    }
    return retVal;
}

bool Button2IsPressed(void)
{
    return button2_debounced_state;
}

bool Button2IsPhysicallyPressed(void)
{
    return (uint8_t)USERSW2_GetValue() == (uint8_t)BUTTON_ACTIVE;
}
