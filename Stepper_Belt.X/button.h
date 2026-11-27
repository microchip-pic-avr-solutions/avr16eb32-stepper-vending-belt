/*
[2026] Microchip Technology Inc. and its subsidiaries.
 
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

#ifndef BUTTON_H
#define BUTTON_H

#include <stdbool.h>

// USERSW2 is active-low because its input pull-up is enabled
#define BUTTON_ACTIVE           (0U)
// Button2GetStatus() is called from the approximately 1 ms RTC tick
#define BUTTON_TIME_STEP        (1U)     // milliseconds 
#define BUTTON_DEBOUNCE_TIME    (20U)    // stable samples required to accept an edge
#define BUTTON_TIME_LONG        (1000U)  // held time that produces a long-press event

// Events returned by Button2GetStatus(); idle means no new event
typedef enum
{
    BUTTON_IDLE = 0U,
    BUTTON_SHORT_PRESS,
    BUTTON_LONG_PRESS
} button_state_t;

// Sample USERSW2, update debounce/hold-time state, and return a new event
button_state_t Button2GetStatus(void);
// Return the stable, debounced button level
bool Button2IsPressed(void);
// Return the instantaneous active-low pin level without debounce
bool Button2IsPhysicallyPressed(void);

#endif /* BUTTON_H */
