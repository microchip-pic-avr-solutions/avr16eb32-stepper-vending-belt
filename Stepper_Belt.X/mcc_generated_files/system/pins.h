/**
 * Generated Pins header File
 * 
 * @file pins.h
 * 
 * @defgroup  pinsdriver Pins Driver
 * 
 * @brief This is generated driver header for pins. 
 *        This header file provides APIs for all pins selected in the GUI.
 *
 * @version Driver Version  1.1.0
*/

/*
© [2026] Microchip Technology Inc. and its subsidiaries.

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

#ifndef PINS_H_INCLUDED
#define PINS_H_INCLUDED

#include <avr/io.h>
#include "./port.h"

//get/set IO_PF2 aliases
#define IO_PF2_SetHigh() do { PORTF_OUTSET = 0x4; } while(0)
#define IO_PF2_SetLow() do { PORTF_OUTCLR = 0x4; } while(0)
#define IO_PF2_Toggle() do { PORTF_OUTTGL = 0x4; } while(0)
#define IO_PF2_GetValue() (VPORTF.IN & (0x1 << 2))
#define IO_PF2_SetDigitalInput() do { PORTF_DIRCLR = 0x4; } while(0)
#define IO_PF2_SetDigitalOutput() do { PORTF_DIRSET = 0x4; } while(0)
#define IO_PF2_SetPullUp() do { PORTF_PIN2CTRL  |= PORT_PULLUPEN_bm; } while(0)
#define IO_PF2_ResetPullUp() do { PORTF_PIN2CTRL  &= ~PORT_PULLUPEN_bm; } while(0)
#define IO_PF2_SetInverted() do { PORTF_PIN2CTRL  |= PORT_INVEN_bm; } while(0)
#define IO_PF2_ResetInverted() do { PORTF_PIN2CTRL  &= ~PORT_INVEN_bm; } while(0)
#define IO_PF2_DisableInterruptOnChange() do { PORTF.PIN2CTRL = (PORTF.PIN2CTRL & ~PORT_ISC_gm) | 0x0 ; } while(0)
#define IO_PF2_EnableInterruptForBothEdges() do { PORTF.PIN2CTRL = (PORTF.PIN2CTRL & ~PORT_ISC_gm) | 0x1 ; } while(0)
#define IO_PF2_EnableInterruptForRisingEdge() do { PORTF.PIN2CTRL = (PORTF.PIN2CTRL & ~PORT_ISC_gm) | 0x2 ; } while(0)
#define IO_PF2_EnableInterruptForFallingEdge() do { PORTF.PIN2CTRL = (PORTF.PIN2CTRL & ~PORT_ISC_gm) | 0x3 ; } while(0)
#define IO_PF2_DisableDigitalInputBuffer() do { PORTF.PIN2CTRL = (PORTF.PIN2CTRL & ~PORT_ISC_gm) | 0x4 ; } while(0)
#define IO_PF2_EnableInterruptForLowLevelSensing() do { PORTF.PIN2CTRL = (PORTF.PIN2CTRL & ~PORT_ISC_gm) | 0x5 ; } while(0)
#define PF2_SetInterruptHandler IO_PF2_SetInterruptHandler

//get/set WEX0_WO0 aliases
#define WEX0_WO0_SetHigh() do { PORTD_OUTSET = 0x1; } while(0)
#define WEX0_WO0_SetLow() do { PORTD_OUTCLR = 0x1; } while(0)
#define WEX0_WO0_Toggle() do { PORTD_OUTTGL = 0x1; } while(0)
#define WEX0_WO0_GetValue() (VPORTD.IN & (0x1 << 0))
#define WEX0_WO0_SetDigitalInput() do { PORTD_DIRCLR = 0x1; } while(0)
#define WEX0_WO0_SetDigitalOutput() do { PORTD_DIRSET = 0x1; } while(0)
#define WEX0_WO0_SetPullUp() do { PORTD_PIN0CTRL  |= PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO0_ResetPullUp() do { PORTD_PIN0CTRL  &= ~PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO0_SetInverted() do { PORTD_PIN0CTRL  |= PORT_INVEN_bm; } while(0)
#define WEX0_WO0_ResetInverted() do { PORTD_PIN0CTRL  &= ~PORT_INVEN_bm; } while(0)
#define WEX0_WO0_DisableInterruptOnChange() do { PORTD.PIN0CTRL = (PORTD.PIN0CTRL & ~PORT_ISC_gm) | 0x0 ; } while(0)
#define WEX0_WO0_EnableInterruptForBothEdges() do { PORTD.PIN0CTRL = (PORTD.PIN0CTRL & ~PORT_ISC_gm) | 0x1 ; } while(0)
#define WEX0_WO0_EnableInterruptForRisingEdge() do { PORTD.PIN0CTRL = (PORTD.PIN0CTRL & ~PORT_ISC_gm) | 0x2 ; } while(0)
#define WEX0_WO0_EnableInterruptForFallingEdge() do { PORTD.PIN0CTRL = (PORTD.PIN0CTRL & ~PORT_ISC_gm) | 0x3 ; } while(0)
#define WEX0_WO0_DisableDigitalInputBuffer() do { PORTD.PIN0CTRL = (PORTD.PIN0CTRL & ~PORT_ISC_gm) | 0x4 ; } while(0)
#define WEX0_WO0_EnableInterruptForLowLevelSensing() do { PORTD.PIN0CTRL = (PORTD.PIN0CTRL & ~PORT_ISC_gm) | 0x5 ; } while(0)
#define PD0_SetInterruptHandler WEX0_WO0_SetInterruptHandler

//get/set WEX0_WO1 aliases
#define WEX0_WO1_SetHigh() do { PORTD_OUTSET = 0x2; } while(0)
#define WEX0_WO1_SetLow() do { PORTD_OUTCLR = 0x2; } while(0)
#define WEX0_WO1_Toggle() do { PORTD_OUTTGL = 0x2; } while(0)
#define WEX0_WO1_GetValue() (VPORTD.IN & (0x1 << 1))
#define WEX0_WO1_SetDigitalInput() do { PORTD_DIRCLR = 0x2; } while(0)
#define WEX0_WO1_SetDigitalOutput() do { PORTD_DIRSET = 0x2; } while(0)
#define WEX0_WO1_SetPullUp() do { PORTD_PIN1CTRL  |= PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO1_ResetPullUp() do { PORTD_PIN1CTRL  &= ~PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO1_SetInverted() do { PORTD_PIN1CTRL  |= PORT_INVEN_bm; } while(0)
#define WEX0_WO1_ResetInverted() do { PORTD_PIN1CTRL  &= ~PORT_INVEN_bm; } while(0)
#define WEX0_WO1_DisableInterruptOnChange() do { PORTD.PIN1CTRL = (PORTD.PIN1CTRL & ~PORT_ISC_gm) | 0x0 ; } while(0)
#define WEX0_WO1_EnableInterruptForBothEdges() do { PORTD.PIN1CTRL = (PORTD.PIN1CTRL & ~PORT_ISC_gm) | 0x1 ; } while(0)
#define WEX0_WO1_EnableInterruptForRisingEdge() do { PORTD.PIN1CTRL = (PORTD.PIN1CTRL & ~PORT_ISC_gm) | 0x2 ; } while(0)
#define WEX0_WO1_EnableInterruptForFallingEdge() do { PORTD.PIN1CTRL = (PORTD.PIN1CTRL & ~PORT_ISC_gm) | 0x3 ; } while(0)
#define WEX0_WO1_DisableDigitalInputBuffer() do { PORTD.PIN1CTRL = (PORTD.PIN1CTRL & ~PORT_ISC_gm) | 0x4 ; } while(0)
#define WEX0_WO1_EnableInterruptForLowLevelSensing() do { PORTD.PIN1CTRL = (PORTD.PIN1CTRL & ~PORT_ISC_gm) | 0x5 ; } while(0)
#define PD1_SetInterruptHandler WEX0_WO1_SetInterruptHandler

//get/set WEX0_WO2 aliases
#define WEX0_WO2_SetHigh() do { PORTD_OUTSET = 0x4; } while(0)
#define WEX0_WO2_SetLow() do { PORTD_OUTCLR = 0x4; } while(0)
#define WEX0_WO2_Toggle() do { PORTD_OUTTGL = 0x4; } while(0)
#define WEX0_WO2_GetValue() (VPORTD.IN & (0x1 << 2))
#define WEX0_WO2_SetDigitalInput() do { PORTD_DIRCLR = 0x4; } while(0)
#define WEX0_WO2_SetDigitalOutput() do { PORTD_DIRSET = 0x4; } while(0)
#define WEX0_WO2_SetPullUp() do { PORTD_PIN2CTRL  |= PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO2_ResetPullUp() do { PORTD_PIN2CTRL  &= ~PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO2_SetInverted() do { PORTD_PIN2CTRL  |= PORT_INVEN_bm; } while(0)
#define WEX0_WO2_ResetInverted() do { PORTD_PIN2CTRL  &= ~PORT_INVEN_bm; } while(0)
#define WEX0_WO2_DisableInterruptOnChange() do { PORTD.PIN2CTRL = (PORTD.PIN2CTRL & ~PORT_ISC_gm) | 0x0 ; } while(0)
#define WEX0_WO2_EnableInterruptForBothEdges() do { PORTD.PIN2CTRL = (PORTD.PIN2CTRL & ~PORT_ISC_gm) | 0x1 ; } while(0)
#define WEX0_WO2_EnableInterruptForRisingEdge() do { PORTD.PIN2CTRL = (PORTD.PIN2CTRL & ~PORT_ISC_gm) | 0x2 ; } while(0)
#define WEX0_WO2_EnableInterruptForFallingEdge() do { PORTD.PIN2CTRL = (PORTD.PIN2CTRL & ~PORT_ISC_gm) | 0x3 ; } while(0)
#define WEX0_WO2_DisableDigitalInputBuffer() do { PORTD.PIN2CTRL = (PORTD.PIN2CTRL & ~PORT_ISC_gm) | 0x4 ; } while(0)
#define WEX0_WO2_EnableInterruptForLowLevelSensing() do { PORTD.PIN2CTRL = (PORTD.PIN2CTRL & ~PORT_ISC_gm) | 0x5 ; } while(0)
#define PD2_SetInterruptHandler WEX0_WO2_SetInterruptHandler

//get/set WEX0_WO3 aliases
#define WEX0_WO3_SetHigh() do { PORTD_OUTSET = 0x8; } while(0)
#define WEX0_WO3_SetLow() do { PORTD_OUTCLR = 0x8; } while(0)
#define WEX0_WO3_Toggle() do { PORTD_OUTTGL = 0x8; } while(0)
#define WEX0_WO3_GetValue() (VPORTD.IN & (0x1 << 3))
#define WEX0_WO3_SetDigitalInput() do { PORTD_DIRCLR = 0x8; } while(0)
#define WEX0_WO3_SetDigitalOutput() do { PORTD_DIRSET = 0x8; } while(0)
#define WEX0_WO3_SetPullUp() do { PORTD_PIN3CTRL  |= PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO3_ResetPullUp() do { PORTD_PIN3CTRL  &= ~PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO3_SetInverted() do { PORTD_PIN3CTRL  |= PORT_INVEN_bm; } while(0)
#define WEX0_WO3_ResetInverted() do { PORTD_PIN3CTRL  &= ~PORT_INVEN_bm; } while(0)
#define WEX0_WO3_DisableInterruptOnChange() do { PORTD.PIN3CTRL = (PORTD.PIN3CTRL & ~PORT_ISC_gm) | 0x0 ; } while(0)
#define WEX0_WO3_EnableInterruptForBothEdges() do { PORTD.PIN3CTRL = (PORTD.PIN3CTRL & ~PORT_ISC_gm) | 0x1 ; } while(0)
#define WEX0_WO3_EnableInterruptForRisingEdge() do { PORTD.PIN3CTRL = (PORTD.PIN3CTRL & ~PORT_ISC_gm) | 0x2 ; } while(0)
#define WEX0_WO3_EnableInterruptForFallingEdge() do { PORTD.PIN3CTRL = (PORTD.PIN3CTRL & ~PORT_ISC_gm) | 0x3 ; } while(0)
#define WEX0_WO3_DisableDigitalInputBuffer() do { PORTD.PIN3CTRL = (PORTD.PIN3CTRL & ~PORT_ISC_gm) | 0x4 ; } while(0)
#define WEX0_WO3_EnableInterruptForLowLevelSensing() do { PORTD.PIN3CTRL = (PORTD.PIN3CTRL & ~PORT_ISC_gm) | 0x5 ; } while(0)
#define PD3_SetInterruptHandler WEX0_WO3_SetInterruptHandler

//get/set WEX0_WO4 aliases
#define WEX0_WO4_SetHigh() do { PORTD_OUTSET = 0x10; } while(0)
#define WEX0_WO4_SetLow() do { PORTD_OUTCLR = 0x10; } while(0)
#define WEX0_WO4_Toggle() do { PORTD_OUTTGL = 0x10; } while(0)
#define WEX0_WO4_GetValue() (VPORTD.IN & (0x1 << 4))
#define WEX0_WO4_SetDigitalInput() do { PORTD_DIRCLR = 0x10; } while(0)
#define WEX0_WO4_SetDigitalOutput() do { PORTD_DIRSET = 0x10; } while(0)
#define WEX0_WO4_SetPullUp() do { PORTD_PIN4CTRL  |= PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO4_ResetPullUp() do { PORTD_PIN4CTRL  &= ~PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO4_SetInverted() do { PORTD_PIN4CTRL  |= PORT_INVEN_bm; } while(0)
#define WEX0_WO4_ResetInverted() do { PORTD_PIN4CTRL  &= ~PORT_INVEN_bm; } while(0)
#define WEX0_WO4_DisableInterruptOnChange() do { PORTD.PIN4CTRL = (PORTD.PIN4CTRL & ~PORT_ISC_gm) | 0x0 ; } while(0)
#define WEX0_WO4_EnableInterruptForBothEdges() do { PORTD.PIN4CTRL = (PORTD.PIN4CTRL & ~PORT_ISC_gm) | 0x1 ; } while(0)
#define WEX0_WO4_EnableInterruptForRisingEdge() do { PORTD.PIN4CTRL = (PORTD.PIN4CTRL & ~PORT_ISC_gm) | 0x2 ; } while(0)
#define WEX0_WO4_EnableInterruptForFallingEdge() do { PORTD.PIN4CTRL = (PORTD.PIN4CTRL & ~PORT_ISC_gm) | 0x3 ; } while(0)
#define WEX0_WO4_DisableDigitalInputBuffer() do { PORTD.PIN4CTRL = (PORTD.PIN4CTRL & ~PORT_ISC_gm) | 0x4 ; } while(0)
#define WEX0_WO4_EnableInterruptForLowLevelSensing() do { PORTD.PIN4CTRL = (PORTD.PIN4CTRL & ~PORT_ISC_gm) | 0x5 ; } while(0)
#define PD4_SetInterruptHandler WEX0_WO4_SetInterruptHandler

//get/set WEX0_WO5 aliases
#define WEX0_WO5_SetHigh() do { PORTD_OUTSET = 0x20; } while(0)
#define WEX0_WO5_SetLow() do { PORTD_OUTCLR = 0x20; } while(0)
#define WEX0_WO5_Toggle() do { PORTD_OUTTGL = 0x20; } while(0)
#define WEX0_WO5_GetValue() (VPORTD.IN & (0x1 << 5))
#define WEX0_WO5_SetDigitalInput() do { PORTD_DIRCLR = 0x20; } while(0)
#define WEX0_WO5_SetDigitalOutput() do { PORTD_DIRSET = 0x20; } while(0)
#define WEX0_WO5_SetPullUp() do { PORTD_PIN5CTRL  |= PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO5_ResetPullUp() do { PORTD_PIN5CTRL  &= ~PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO5_SetInverted() do { PORTD_PIN5CTRL  |= PORT_INVEN_bm; } while(0)
#define WEX0_WO5_ResetInverted() do { PORTD_PIN5CTRL  &= ~PORT_INVEN_bm; } while(0)
#define WEX0_WO5_DisableInterruptOnChange() do { PORTD.PIN5CTRL = (PORTD.PIN5CTRL & ~PORT_ISC_gm) | 0x0 ; } while(0)
#define WEX0_WO5_EnableInterruptForBothEdges() do { PORTD.PIN5CTRL = (PORTD.PIN5CTRL & ~PORT_ISC_gm) | 0x1 ; } while(0)
#define WEX0_WO5_EnableInterruptForRisingEdge() do { PORTD.PIN5CTRL = (PORTD.PIN5CTRL & ~PORT_ISC_gm) | 0x2 ; } while(0)
#define WEX0_WO5_EnableInterruptForFallingEdge() do { PORTD.PIN5CTRL = (PORTD.PIN5CTRL & ~PORT_ISC_gm) | 0x3 ; } while(0)
#define WEX0_WO5_DisableDigitalInputBuffer() do { PORTD.PIN5CTRL = (PORTD.PIN5CTRL & ~PORT_ISC_gm) | 0x4 ; } while(0)
#define WEX0_WO5_EnableInterruptForLowLevelSensing() do { PORTD.PIN5CTRL = (PORTD.PIN5CTRL & ~PORT_ISC_gm) | 0x5 ; } while(0)
#define PD5_SetInterruptHandler WEX0_WO5_SetInterruptHandler

//get/set WEX0_WO6 aliases
#define WEX0_WO6_SetHigh() do { PORTD_OUTSET = 0x40; } while(0)
#define WEX0_WO6_SetLow() do { PORTD_OUTCLR = 0x40; } while(0)
#define WEX0_WO6_Toggle() do { PORTD_OUTTGL = 0x40; } while(0)
#define WEX0_WO6_GetValue() (VPORTD.IN & (0x1 << 6))
#define WEX0_WO6_SetDigitalInput() do { PORTD_DIRCLR = 0x40; } while(0)
#define WEX0_WO6_SetDigitalOutput() do { PORTD_DIRSET = 0x40; } while(0)
#define WEX0_WO6_SetPullUp() do { PORTD_PIN6CTRL  |= PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO6_ResetPullUp() do { PORTD_PIN6CTRL  &= ~PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO6_SetInverted() do { PORTD_PIN6CTRL  |= PORT_INVEN_bm; } while(0)
#define WEX0_WO6_ResetInverted() do { PORTD_PIN6CTRL  &= ~PORT_INVEN_bm; } while(0)
#define WEX0_WO6_DisableInterruptOnChange() do { PORTD.PIN6CTRL = (PORTD.PIN6CTRL & ~PORT_ISC_gm) | 0x0 ; } while(0)
#define WEX0_WO6_EnableInterruptForBothEdges() do { PORTD.PIN6CTRL = (PORTD.PIN6CTRL & ~PORT_ISC_gm) | 0x1 ; } while(0)
#define WEX0_WO6_EnableInterruptForRisingEdge() do { PORTD.PIN6CTRL = (PORTD.PIN6CTRL & ~PORT_ISC_gm) | 0x2 ; } while(0)
#define WEX0_WO6_EnableInterruptForFallingEdge() do { PORTD.PIN6CTRL = (PORTD.PIN6CTRL & ~PORT_ISC_gm) | 0x3 ; } while(0)
#define WEX0_WO6_DisableDigitalInputBuffer() do { PORTD.PIN6CTRL = (PORTD.PIN6CTRL & ~PORT_ISC_gm) | 0x4 ; } while(0)
#define WEX0_WO6_EnableInterruptForLowLevelSensing() do { PORTD.PIN6CTRL = (PORTD.PIN6CTRL & ~PORT_ISC_gm) | 0x5 ; } while(0)
#define PD6_SetInterruptHandler WEX0_WO6_SetInterruptHandler

//get/set WEX0_WO7 aliases
#define WEX0_WO7_SetHigh() do { PORTD_OUTSET = 0x80; } while(0)
#define WEX0_WO7_SetLow() do { PORTD_OUTCLR = 0x80; } while(0)
#define WEX0_WO7_Toggle() do { PORTD_OUTTGL = 0x80; } while(0)
#define WEX0_WO7_GetValue() (VPORTD.IN & (0x1 << 7))
#define WEX0_WO7_SetDigitalInput() do { PORTD_DIRCLR = 0x80; } while(0)
#define WEX0_WO7_SetDigitalOutput() do { PORTD_DIRSET = 0x80; } while(0)
#define WEX0_WO7_SetPullUp() do { PORTD_PIN7CTRL  |= PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO7_ResetPullUp() do { PORTD_PIN7CTRL  &= ~PORT_PULLUPEN_bm; } while(0)
#define WEX0_WO7_SetInverted() do { PORTD_PIN7CTRL  |= PORT_INVEN_bm; } while(0)
#define WEX0_WO7_ResetInverted() do { PORTD_PIN7CTRL  &= ~PORT_INVEN_bm; } while(0)
#define WEX0_WO7_DisableInterruptOnChange() do { PORTD.PIN7CTRL = (PORTD.PIN7CTRL & ~PORT_ISC_gm) | 0x0 ; } while(0)
#define WEX0_WO7_EnableInterruptForBothEdges() do { PORTD.PIN7CTRL = (PORTD.PIN7CTRL & ~PORT_ISC_gm) | 0x1 ; } while(0)
#define WEX0_WO7_EnableInterruptForRisingEdge() do { PORTD.PIN7CTRL = (PORTD.PIN7CTRL & ~PORT_ISC_gm) | 0x2 ; } while(0)
#define WEX0_WO7_EnableInterruptForFallingEdge() do { PORTD.PIN7CTRL = (PORTD.PIN7CTRL & ~PORT_ISC_gm) | 0x3 ; } while(0)
#define WEX0_WO7_DisableDigitalInputBuffer() do { PORTD.PIN7CTRL = (PORTD.PIN7CTRL & ~PORT_ISC_gm) | 0x4 ; } while(0)
#define WEX0_WO7_EnableInterruptForLowLevelSensing() do { PORTD.PIN7CTRL = (PORTD.PIN7CTRL & ~PORT_ISC_gm) | 0x5 ; } while(0)
#define PD7_SetInterruptHandler WEX0_WO7_SetInterruptHandler

//get/set PWM_CAPTURE aliases
#define PWM_CAPTURE_SetHigh() do { PORTF_OUTSET = 0x2; } while(0)
#define PWM_CAPTURE_SetLow() do { PORTF_OUTCLR = 0x2; } while(0)
#define PWM_CAPTURE_Toggle() do { PORTF_OUTTGL = 0x2; } while(0)
#define PWM_CAPTURE_GetValue() (VPORTF.IN & (0x1 << 1))
#define PWM_CAPTURE_SetDigitalInput() do { PORTF_DIRCLR = 0x2; } while(0)
#define PWM_CAPTURE_SetDigitalOutput() do { PORTF_DIRSET = 0x2; } while(0)
#define PWM_CAPTURE_SetPullUp() do { PORTF_PIN1CTRL  |= PORT_PULLUPEN_bm; } while(0)
#define PWM_CAPTURE_ResetPullUp() do { PORTF_PIN1CTRL  &= ~PORT_PULLUPEN_bm; } while(0)
#define PWM_CAPTURE_SetInverted() do { PORTF_PIN1CTRL  |= PORT_INVEN_bm; } while(0)
#define PWM_CAPTURE_ResetInverted() do { PORTF_PIN1CTRL  &= ~PORT_INVEN_bm; } while(0)
#define PWM_CAPTURE_DisableInterruptOnChange() do { PORTF.PIN1CTRL = (PORTF.PIN1CTRL & ~PORT_ISC_gm) | 0x0 ; } while(0)
#define PWM_CAPTURE_EnableInterruptForBothEdges() do { PORTF.PIN1CTRL = (PORTF.PIN1CTRL & ~PORT_ISC_gm) | 0x1 ; } while(0)
#define PWM_CAPTURE_EnableInterruptForRisingEdge() do { PORTF.PIN1CTRL = (PORTF.PIN1CTRL & ~PORT_ISC_gm) | 0x2 ; } while(0)
#define PWM_CAPTURE_EnableInterruptForFallingEdge() do { PORTF.PIN1CTRL = (PORTF.PIN1CTRL & ~PORT_ISC_gm) | 0x3 ; } while(0)
#define PWM_CAPTURE_DisableDigitalInputBuffer() do { PORTF.PIN1CTRL = (PORTF.PIN1CTRL & ~PORT_ISC_gm) | 0x4 ; } while(0)
#define PWM_CAPTURE_EnableInterruptForLowLevelSensing() do { PORTF.PIN1CTRL = (PORTF.PIN1CTRL & ~PORT_ISC_gm) | 0x5 ; } while(0)
#define PF1_SetInterruptHandler PWM_CAPTURE_SetInterruptHandler

//get/set USERSW2 aliases
#define USERSW2_SetHigh() do { PORTF_OUTSET = 0x8; } while(0)
#define USERSW2_SetLow() do { PORTF_OUTCLR = 0x8; } while(0)
#define USERSW2_Toggle() do { PORTF_OUTTGL = 0x8; } while(0)
#define USERSW2_GetValue() (VPORTF.IN & (0x1 << 3))
#define USERSW2_SetDigitalInput() do { PORTF_DIRCLR = 0x8; } while(0)
#define USERSW2_SetDigitalOutput() do { PORTF_DIRSET = 0x8; } while(0)
#define USERSW2_SetPullUp() do { PORTF_PIN3CTRL  |= PORT_PULLUPEN_bm; } while(0)
#define USERSW2_ResetPullUp() do { PORTF_PIN3CTRL  &= ~PORT_PULLUPEN_bm; } while(0)
#define USERSW2_SetInverted() do { PORTF_PIN3CTRL  |= PORT_INVEN_bm; } while(0)
#define USERSW2_ResetInverted() do { PORTF_PIN3CTRL  &= ~PORT_INVEN_bm; } while(0)
#define USERSW2_DisableInterruptOnChange() do { PORTF.PIN3CTRL = (PORTF.PIN3CTRL & ~PORT_ISC_gm) | 0x0 ; } while(0)
#define USERSW2_EnableInterruptForBothEdges() do { PORTF.PIN3CTRL = (PORTF.PIN3CTRL & ~PORT_ISC_gm) | 0x1 ; } while(0)
#define USERSW2_EnableInterruptForRisingEdge() do { PORTF.PIN3CTRL = (PORTF.PIN3CTRL & ~PORT_ISC_gm) | 0x2 ; } while(0)
#define USERSW2_EnableInterruptForFallingEdge() do { PORTF.PIN3CTRL = (PORTF.PIN3CTRL & ~PORT_ISC_gm) | 0x3 ; } while(0)
#define USERSW2_DisableDigitalInputBuffer() do { PORTF.PIN3CTRL = (PORTF.PIN3CTRL & ~PORT_ISC_gm) | 0x4 ; } while(0)
#define USERSW2_EnableInterruptForLowLevelSensing() do { PORTF.PIN3CTRL = (PORTF.PIN3CTRL & ~PORT_ISC_gm) | 0x5 ; } while(0)
#define PF3_SetInterruptHandler USERSW2_SetInterruptHandler

//get/set USERSW1 aliases
#define USERSW1_SetHigh() do { PORTF_OUTSET = 0x40; } while(0)
#define USERSW1_SetLow() do { PORTF_OUTCLR = 0x40; } while(0)
#define USERSW1_Toggle() do { PORTF_OUTTGL = 0x40; } while(0)
#define USERSW1_GetValue() (VPORTF.IN & (0x1 << 6))
#define USERSW1_SetDigitalInput() do { PORTF_DIRCLR = 0x40; } while(0)
#define USERSW1_SetDigitalOutput() do { PORTF_DIRSET = 0x40; } while(0)
#define USERSW1_SetPullUp() do { PORTF_PIN6CTRL  |= PORT_PULLUPEN_bm; } while(0)
#define USERSW1_ResetPullUp() do { PORTF_PIN6CTRL  &= ~PORT_PULLUPEN_bm; } while(0)
#define USERSW1_SetInverted() do { PORTF_PIN6CTRL  |= PORT_INVEN_bm; } while(0)
#define USERSW1_ResetInverted() do { PORTF_PIN6CTRL  &= ~PORT_INVEN_bm; } while(0)
#define USERSW1_DisableInterruptOnChange() do { PORTF.PIN6CTRL = (PORTF.PIN6CTRL & ~PORT_ISC_gm) | 0x0 ; } while(0)
#define USERSW1_EnableInterruptForBothEdges() do { PORTF.PIN6CTRL = (PORTF.PIN6CTRL & ~PORT_ISC_gm) | 0x1 ; } while(0)
#define USERSW1_EnableInterruptForRisingEdge() do { PORTF.PIN6CTRL = (PORTF.PIN6CTRL & ~PORT_ISC_gm) | 0x2 ; } while(0)
#define USERSW1_EnableInterruptForFallingEdge() do { PORTF.PIN6CTRL = (PORTF.PIN6CTRL & ~PORT_ISC_gm) | 0x3 ; } while(0)
#define USERSW1_DisableDigitalInputBuffer() do { PORTF.PIN6CTRL = (PORTF.PIN6CTRL & ~PORT_ISC_gm) | 0x4 ; } while(0)
#define USERSW1_EnableInterruptForLowLevelSensing() do { PORTF.PIN6CTRL = (PORTF.PIN6CTRL & ~PORT_ISC_gm) | 0x5 ; } while(0)
#define PF6_SetInterruptHandler USERSW1_SetInterruptHandler

/**
 * @ingroup  pinsdriver
 * @brief GPIO and peripheral I/O initialization
 * @param none
 * @return none
 */
void PIN_MANAGER_Initialize();

/**
 * @ingroup  pinsdriver
 * @brief Default Interrupt Handler for IO_PF2 pin. 
 *        This is a predefined interrupt handler to be used together with the IO_PF2_SetInterruptHandler() method.
 *        This handler is called every time the IO_PF2 ISR is executed. 
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param none
 * @return none
 */
void IO_PF2_DefaultInterruptHandler(void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt Handler Setter for IO_PF2 pin input-sense-config functionality.
 *        Allows selecting an interrupt handler for IO_PF2 at application runtime
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param InterruptHandler function pointer.
 * @return none
 */
void IO_PF2_SetInterruptHandler(void (* interruptHandler)(void)) ; 

/**
 * @ingroup  pinsdriver
 * @brief Default Interrupt Handler for WEX0_WO0 pin. 
 *        This is a predefined interrupt handler to be used together with the WEX0_WO0_SetInterruptHandler() method.
 *        This handler is called every time the WEX0_WO0 ISR is executed. 
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param none
 * @return none
 */
void WEX0_WO0_DefaultInterruptHandler(void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt Handler Setter for WEX0_WO0 pin input-sense-config functionality.
 *        Allows selecting an interrupt handler for WEX0_WO0 at application runtime
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param InterruptHandler function pointer.
 * @return none
 */
void WEX0_WO0_SetInterruptHandler(void (* interruptHandler)(void)) ; 

/**
 * @ingroup  pinsdriver
 * @brief Default Interrupt Handler for WEX0_WO1 pin. 
 *        This is a predefined interrupt handler to be used together with the WEX0_WO1_SetInterruptHandler() method.
 *        This handler is called every time the WEX0_WO1 ISR is executed. 
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param none
 * @return none
 */
void WEX0_WO1_DefaultInterruptHandler(void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt Handler Setter for WEX0_WO1 pin input-sense-config functionality.
 *        Allows selecting an interrupt handler for WEX0_WO1 at application runtime
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param InterruptHandler function pointer.
 * @return none
 */
void WEX0_WO1_SetInterruptHandler(void (* interruptHandler)(void)) ; 

/**
 * @ingroup  pinsdriver
 * @brief Default Interrupt Handler for WEX0_WO2 pin. 
 *        This is a predefined interrupt handler to be used together with the WEX0_WO2_SetInterruptHandler() method.
 *        This handler is called every time the WEX0_WO2 ISR is executed. 
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param none
 * @return none
 */
void WEX0_WO2_DefaultInterruptHandler(void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt Handler Setter for WEX0_WO2 pin input-sense-config functionality.
 *        Allows selecting an interrupt handler for WEX0_WO2 at application runtime
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param InterruptHandler function pointer.
 * @return none
 */
void WEX0_WO2_SetInterruptHandler(void (* interruptHandler)(void)) ; 

/**
 * @ingroup  pinsdriver
 * @brief Default Interrupt Handler for WEX0_WO3 pin. 
 *        This is a predefined interrupt handler to be used together with the WEX0_WO3_SetInterruptHandler() method.
 *        This handler is called every time the WEX0_WO3 ISR is executed. 
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param none
 * @return none
 */
void WEX0_WO3_DefaultInterruptHandler(void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt Handler Setter for WEX0_WO3 pin input-sense-config functionality.
 *        Allows selecting an interrupt handler for WEX0_WO3 at application runtime
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param InterruptHandler function pointer.
 * @return none
 */
void WEX0_WO3_SetInterruptHandler(void (* interruptHandler)(void)) ; 

/**
 * @ingroup  pinsdriver
 * @brief Default Interrupt Handler for WEX0_WO4 pin. 
 *        This is a predefined interrupt handler to be used together with the WEX0_WO4_SetInterruptHandler() method.
 *        This handler is called every time the WEX0_WO4 ISR is executed. 
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param none
 * @return none
 */
void WEX0_WO4_DefaultInterruptHandler(void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt Handler Setter for WEX0_WO4 pin input-sense-config functionality.
 *        Allows selecting an interrupt handler for WEX0_WO4 at application runtime
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param InterruptHandler function pointer.
 * @return none
 */
void WEX0_WO4_SetInterruptHandler(void (* interruptHandler)(void)) ; 

/**
 * @ingroup  pinsdriver
 * @brief Default Interrupt Handler for WEX0_WO5 pin. 
 *        This is a predefined interrupt handler to be used together with the WEX0_WO5_SetInterruptHandler() method.
 *        This handler is called every time the WEX0_WO5 ISR is executed. 
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param none
 * @return none
 */
void WEX0_WO5_DefaultInterruptHandler(void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt Handler Setter for WEX0_WO5 pin input-sense-config functionality.
 *        Allows selecting an interrupt handler for WEX0_WO5 at application runtime
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param InterruptHandler function pointer.
 * @return none
 */
void WEX0_WO5_SetInterruptHandler(void (* interruptHandler)(void)) ; 

/**
 * @ingroup  pinsdriver
 * @brief Default Interrupt Handler for WEX0_WO6 pin. 
 *        This is a predefined interrupt handler to be used together with the WEX0_WO6_SetInterruptHandler() method.
 *        This handler is called every time the WEX0_WO6 ISR is executed. 
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param none
 * @return none
 */
void WEX0_WO6_DefaultInterruptHandler(void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt Handler Setter for WEX0_WO6 pin input-sense-config functionality.
 *        Allows selecting an interrupt handler for WEX0_WO6 at application runtime
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param InterruptHandler function pointer.
 * @return none
 */
void WEX0_WO6_SetInterruptHandler(void (* interruptHandler)(void)) ; 

/**
 * @ingroup  pinsdriver
 * @brief Default Interrupt Handler for WEX0_WO7 pin. 
 *        This is a predefined interrupt handler to be used together with the WEX0_WO7_SetInterruptHandler() method.
 *        This handler is called every time the WEX0_WO7 ISR is executed. 
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param none
 * @return none
 */
void WEX0_WO7_DefaultInterruptHandler(void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt Handler Setter for WEX0_WO7 pin input-sense-config functionality.
 *        Allows selecting an interrupt handler for WEX0_WO7 at application runtime
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param InterruptHandler function pointer.
 * @return none
 */
void WEX0_WO7_SetInterruptHandler(void (* interruptHandler)(void)) ; 

/**
 * @ingroup  pinsdriver
 * @brief Default Interrupt Handler for PWM_CAPTURE pin. 
 *        This is a predefined interrupt handler to be used together with the PWM_CAPTURE_SetInterruptHandler() method.
 *        This handler is called every time the PWM_CAPTURE ISR is executed. 
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param none
 * @return none
 */
void PWM_CAPTURE_DefaultInterruptHandler(void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt Handler Setter for PWM_CAPTURE pin input-sense-config functionality.
 *        Allows selecting an interrupt handler for PWM_CAPTURE at application runtime
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param InterruptHandler function pointer.
 * @return none
 */
void PWM_CAPTURE_SetInterruptHandler(void (* interruptHandler)(void)) ; 

/**
 * @ingroup  pinsdriver
 * @brief Default Interrupt Handler for USERSW2 pin. 
 *        This is a predefined interrupt handler to be used together with the USERSW2_SetInterruptHandler() method.
 *        This handler is called every time the USERSW2 ISR is executed. 
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param none
 * @return none
 */
void USERSW2_DefaultInterruptHandler(void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt Handler Setter for USERSW2 pin input-sense-config functionality.
 *        Allows selecting an interrupt handler for USERSW2 at application runtime
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param InterruptHandler function pointer.
 * @return none
 */
void USERSW2_SetInterruptHandler(void (* interruptHandler)(void)) ; 

/**
 * @ingroup  pinsdriver
 * @brief Default Interrupt Handler for USERSW1 pin. 
 *        This is a predefined interrupt handler to be used together with the USERSW1_SetInterruptHandler() method.
 *        This handler is called every time the USERSW1 ISR is executed. 
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param none
 * @return none
 */
void USERSW1_DefaultInterruptHandler(void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt Handler Setter for USERSW1 pin input-sense-config functionality.
 *        Allows selecting an interrupt handler for USERSW1 at application runtime
 * @pre PIN_MANAGER_Initialize() has been called at least once
 * @param InterruptHandler function pointer.
 * @return none
 */
void USERSW1_SetInterruptHandler(void (* interruptHandler)(void)) ; 
#endif /* PINS_H_INCLUDED */
