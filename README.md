[![MCHP](images/microchip.png)](https://www.microchip.com)

## Vending Machine Belt Control With Stepper Motor and Linear Inductive Sensor

<br>This repository features a stepper motor control application, which is designed for a vending machine belt control and implemented using the AVR16EB32 microcontroller (MCU). Refer to the [*Release Notes*](#release-notes) section to see the available functionality of the current release.

<br>The aim of this application is to simulate the precise movement of a conveyor belt or product delivery belt over a fixed or configurable distance each time a button is pressed. Although a stepper motor may miss steps when operated in open-loop mode, closed-loop control with absolute position feedback from a sensor can detect and correct position errors. If the sensor is mounted on the motor (for example, a circular Hall-effect sensor) it may not detect slippage in the mechanical connection between the motor and the belt. A linear position sensor is therefore recommended.

<br>The linear inductive sensor provided by Microchip is used to detect the absolute position from the duty cycle of a Pulse-Width Modulation (PWM) signal and spin the motor until the exact target position is achieved.

<br>AVR® EB has dedicated peripherals, such as the Timer Counter type E (TCE) and the Waveform Extension (WEX), whose hardware capabilities are designed to handle functions typically managed by software in motor control, as described in the [Getting Started with the TCE and WEX](https://onlinedocs.microchip.com/oxy/GUID-8FB8D192-E8C9-4748-B991-D4D842E01591-en-US-1/index.html) and in the [AVR® EB Data Sheet](https://www.microchip.com/en-us/product/avr16eb32#document-table).

<h2> Table of Contents </h2>

- [Vending Machine Belt Control With Stepper Motor and Linear Inductive Sensor](#vending-machine-belt-control-with-stepper-motor-and-linear-inductive-sensor)
- [Release Notes](#release-notes)
- [Related Documentation](#related-documentation)
- [Software Used](#software-used)
- [Hardware Used](#hardware-used)
- [Demo Image](#demo-image)
- [Solution Diagram](#solution-diagram)
- [Quick Start Guide](#quick-start-guide)
  - [Physical Setup](#physical-setup)
  - [Pin Mapping Legend](#pin-mapping-legend)
  - [Configuration Settings](#configuration-settings)
- [Programming the AVR® MCU](#programming-the-avr-mcu)
  - [Programming Using MPLAB® X IDE](#programming-using-mplab-x-ide)
  - [Programming Using VS Code®](#programming-using-vs-code)
- [Software Description](#software-description)
  - [Application Block Overview](#application-block-overview)
  - [Application Flowchart](#application-flowchart)
  - [Application Programming Interface Functions](#application-programming-interface-functions)
  - [Configurable Parameters](#configurable-parameters)
  - [Application Interrupt Window Time](#application-interrupt-window-time)
  - [Motor Drive Sequence](#motor-drive-sequence)
  - [Linear Inductive Sensor Asolute Position](#linear-inductive-sensor-asolute-position)
- [Results](#results)
- [Summary](#summary)

## Release Notes

Version 1.0.0 features:

- Support for stepper motors
- Absolute position detection with Target mode from PWM signal (inductive sensor feedback)
- Voltage Bus analog measurement at run time
- Support for Full-Step, Half-Step and Micro-step (0.05625 electrical degrees per step) modes
- PWM switching frequency at 20 kHz

## Related Documentation

More details and code examples on the AVR16EB32 can be found at the following links:

- [AVR<sup>®</sup> EB Product Page](https://www.microchip.com/en-us/products/microcontrollers-and-microprocessors/8-bit-mcus/avr-mcus/avr-eb?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-EB&utm_content=avr16eb32-stepper-inductive-sensor-github&utm_bu=MCU08)
- [AVR<sup>®</sup> EB Code Examples](https://github.com/microchip-pic-avr-examples?q=AVR16EB32)
- [AVR<sup>®</sup> EB Stepper Example Code on GitHub](https://github.com/microchip-pic-avr-examples/avr16eb32-stepper-drive-mplab-mcc)
- [Stepper Driver Reference Design](https://www.microchip.com/en-us/tools-resources/reference-designs/smart-stepper-motor-driver)

## Software Used

- [MPLAB® X IDE v6.35 or newer](https://www.microchip.com/en-us/tools-resources/develop/mplab-x-ide?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-EB&utm_content=avr16eb32-stepper-inductive-sensor-github&utm_bu=MCU08)
- [MPLAB Code Configurator (MCC) v5.9.0 or newer](https://www.microchip.com/en-us/tools-resources/configure/mplab-code-configurator?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-EB&utm_content=avr16eb32-stepper-inductive-sensor-github&utm_bu=MCU08)
- [MPLAB® Tools for VS Code® v1.2.5 or newer](https://www.microchip.com/en-us/tools-resources/develop/mplab-tools-vs-code?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-EB&utm_content=avr16eb32-stepper-inductive-sensor-github&utm_bu=MCU08)
- [MPLAB® XC8 v4.00 or newer](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-EB&utm_content=avr16eb32-stepper-inductive-sensor-github&utm_bu=MCU08)
- [AVR-Ex DFP v2.12.239 or newer](https://packs.download.microchip.com/)

## Hardware Used

- [AVR<sup>®</sup> EB](https://www.microchip.com/en-us/products/microcontrollers-and-microprocessors/8-bit-mcus/avr-mcus/avr-eb?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-EB&utm_content=avr16eb32-stepper-inductive-sensor-github&utm_bu=MCU08)
- [LX34211 Inductive Position Sensor Evaluation Boards/Kits (EV56P59A)](https://www.microchip.com/en-us/development-tool/ev56p59a)
- Stepper driver board (design files can be requested [here](https://www.microchip.com/en-us/tools-resources/reference-designs/smart-stepper-motor-driver)). This PCB is designed to be mounted to the back of a NEMA 17 motor (42 mm x 42 mm)
- Bipolar stepper motor (such as US-17HS4401S)
- A voltage power supply (12-24V nominal and 1-3A current capability, depending on the chosen motor)
- Programmer [PICkit™ 4](https://www.microchip.com/en-us/development-tool/pg164140) or  [PICkit™ 5](https://www.microchip.com/en-us/development-tool/pg164150)

## Demo Image
<br><img src="images/Vending_Machine_Belt.png">

## Solution Diagram

<br><img src="images/solution_diagram.png">

## Quick Start Guide

### Physical Setup

The AVR16EB32 is used along with the stepper driver board, the stepper motor, a linear inductive sensor for position feedback and a voltage power supply.

<br>Connection steps:

1. Connect the motor phase wires to the connector from the stepper driver board.
2. Connect the LX34211 Inductive Position Sensor wires to the stepper driver board.
3. Connect the voltage power supply wires to the connector from the stepper driver board, and power it.
4. Connect the Pickit 5 to the designated connector of the stepper driver board, and to a laptop/PC through an USB cable.
5. Program the AVR16EB32 present on the stepper driver board.
6. Disconnect the Pickit 5.

<h4> Example Setup</h4>

<br><img src="images/full_setup.png">

### Pin Mapping Legend

<h4>Pin Mapping Legend From AVR16EB32 to the Stepper Driver Board</h4>

| Pin Name                        | AVR16EB32 Pin         | Stepper Driver Pin    |
|:-------------------------------:|:---------------------:|:---------------------:|
|Drive A High                     |PD0                    | P1H                   |
|Drive A Low                      |PD1                    | P1L                   |
|Drive B High                     |PD2                    | P2H                   |
|Drive B Low                      |PD3                    | P2L                   |
|Drive C High                     |PD4                    | P3H                   |
|Drive C Low                      |PD5                    | P3L                   |
|Drive D High                     |PD6                    | P4H                   |
|Drive D Low                      |PD7                    | P4L                   |
|Load/Unload push button          |PF3                    | AN1                   |
|Inductive sensor PWM input       |PF1                    | DIR                   |
|V<sub>BUS</sub>                  |PF2                    | SENSE                 |

### Configuration Settings

<br>The following configuration settings (apart from the default values) are needed to run the demo with the US-17HS4401S motor. Edit the settings in the [`position_control.h`](#configurable-parameters) and [`stepper.h`](#configurable-parameters) configuration files according to the usage scenario.

<h3> Stepper Settings </h3>

```c
// Motor parameters used by the voltage-compensation and speed conversions
#define R                           2.4                 // Motor windings resistance  [ohm]
#define I_OUT                       100                 // Motor output current limit [mA] 
#define STEP_SIZE                   1.8                 // Motor degrees/full-step 
#define KV                          5.6                 // Proportionality constant for BEMF compensation 1.0 ... 10.0 
#define RELEASE_IN_IDLE             true                // True: To save power, current to the motor coils is switched off


// Select the desired stepping mode(only one of them) 
//#define STEPPING_MODE FULL_STEP
//#define STEPPING_MODE HALF_STEP
#define STEPPING_MODE               MICRO_STEP


// Board VBUS divider and ADC reference calibration
#define K_VBUS                      11.0                   // Board voltage divider ratio 
#define ADC_VREF                    5.00                   // ADC Voltage Reference 

```

<br><h3> Position Control Settings </h3>

```c
// PWM feedback limits; TCB1 runs at F_CPU/2 and has a 16-bit counter
#define PWM_MIN_FREQ_HZ             160     // Lower bound imposed by capture counter range 
#define PWM_MAX_FREQ_HZ             1000    // Higher bound based on inductive sensor specifications
#define PWM_MIN_DUTY_PERMILLE       100     // 10% duty maps to the minimum position 
#define PWM_MAX_DUTY_PERMILLE       900     // 90% duty maps to the maximum position 
#define PWM_LIMIT_MARGIN_PERMILLE   2       // Allow capture quantization near travel limits 
#define PWM_TIMEOUT_TICKS           20U     // Invalidate feedback after 20 nominal 1 ms ticks 
#define PROGRESS_TIMEOUT_TICKS      2000U   // Check for progress after two nominal seconds 
#define MIN_PROGRESS_STEPS          3       // Minimum sensor travel to count as motion progress 
#define WRONG_WAY_STEPS             300     // Ignore small reversals below 12 mm 
#define WRONG_WAY_CONFIRMATION_FRAMES 3     // Require consecutive fresh PWM frames 

// Calibrated belt travel used to convert sensor duty to position steps
#define MAX_TRAVEL_MM               100     // Mechanical travel represented by the sensor range 
#define STEPS_PER_MM                25      // Calibrated position steps per millimetre 
#define MAX_POSITION_STEPS          ((int32_t)MAX_TRAVEL_MM * STEPS_PER_MM)
#define MIN_POSITION_STEPS          0

// Each accepted button press advances one segment of belt travel
#define BUTTON_TRAVEL_MM            10
#define BUTTON_TRAVEL_STEPS          ((int32_t)BUTTON_TRAVEL_MM * STEPS_PER_MM)

```

## Programming the AVR® MCU

This code example supports both MPLAB X IDE and Visual Studio Code (VS Code) for programming the hardware. The processes for programming the boards using the two tools are described below.

### Programming Using MPLAB® X IDE

This chapter demonstrates how to use the MPLAB X IDE to program an AVR device with an `Example_Project.X`. This is applicable to other projects.

1. Connect the board to the PC.

2. Open the `Example_Project.X` project in MPLAB® X IDE.

3. Right click the project and select Set as Main Project.
  <br>
  <br><img src="images/set_main_project.png">

4. Select the desired configuration.
  <br>
  <br><img src="images/select_config.png">

5. Clean and build the `Example Project.X` project by clicking **Clean and Build Project**.
  <br>
  <br><img src="images/clean_build_compile.png">

6. Click **Make and Program Device** to program the project to the board.
  <br>
  <br><img src="images/program_project.png">

### Programming Using VS Code®

This chapter demonstrates how to use the VS Code to program an AVR device with an `Example_Project.X`. This is applicable to other projects.

1.  Connect the board to the PC.

2.  Open the `Example_Project.X` project in VS Code.

3.  Clean and build the project.
    <br>Press `Ctrl` + `Shift` + `P` on the keyboard and select MPLAB CMake: Clean and Build.
    <br>
    <br><img src="images/Program_Clean_and_Build.png" width="800">

4.  Select the desired configuration.
    <br>
    <br><img src="images/Program_Select_Config.png" width="800">

5.  Program the project to the board.
    <br>Press `Ctrl` + `Shift` + `P` on the keyboard and select MPLAB: Program device.
    <br>
    <br><img src="images/Program_Make_and_Program_Device.png" width="800">

6.  Select the desired configuration.
    <br>
    <br><img src="images/Program_Select_Config.png" width="800">

7.  Select AVRxxxxx Curiosity Nano in the Connected Hardware Tool section of the project settings.
    <br>
    <br><img src="images/Program_Tool_Selection.png" width="800">
    <br>

<b>Important!</b>
<br>When trying to program the board, a pop-up window might show up saying the build for that project is not found. If the window appears, click the **Debug Anyway** button.

## Software Description

### Application Block Overview

<br><img src="images/application_block_overview.png">

### Application Flowchart

<br><img src="images/Stepper_Belt_Application_Flowchart.png">

1. Short press the SW2 button on the stepper driver board. A new position target is set, based on the value from the `BUTTON_TRAVEL_MM` parameter. The motor starts spinning in a counter clockwise (CCW) direction until the PWM duty cyle acquired from the inductive sensor — which indicates the absolute position — matches with the target position. This command is used to unload objects from the vending machine belt.
2. Short press the button from SW2 button again. A new position target is set, based on the value from the `BUTTON_TRAVEL_MM` parameter.The motor starts spinning in CCW direction. If the new target exceeds the maximum travel distance value from the `MAX_TRAVEL_MM` parameter, the motor spins until `MAX_TRAVEL_MM` is reached and stops.
3. Short press the SW2 button on the stepper driver board. The new target position is set to ’`0`’. The motor starts spinnning in a clockwise (CW) direction until it returns to the initial position. This command is used to reload the vending machine belt.

### Application Programming Interface Functions

<br> The public APIs available to users in `stepper.h` and `position_control.h` are as follows:

<br>• <b>`Stepper_Init()`</b> — Initialization function, needs to be called before any other function
<br>• <b>`Stepper_TimeTick()`</b> — Represents the motor time base and is called periodically from an interrupt context
<br>• <b>`Stepper_Move()`</b> — Spins the motor in open-loop with a certain number of steps, a chosen acceleration or deceleration, and based on the speed limit and the voltage bus parameter
<br>• <b>`Stepper_GetVbus()`</b> — Returns the voltage value expressed in millivolts
<br>• <b>`PositionControl_Init()`</b> — Initializes the controller state and routes PF1 PWM events to TCB1 capture
<br>• <b>`PositionControl_Update()`</b> — Processes new PWM captures and advances the requested move
<br>• <b>`PositionControl_MoveToPosition(target_steps)`</b> — Requests an absolute sensor-coordinate target
<br>• <b>`PositionControl_GetState()`</b> — Reads the controller state for application sequencing
<br>• <b>`PositionControl_GetPosition()`</b> — Returns the latest filtered sensor position in calibrated position steps
<br>• <b>`PositionControl_TimeTick(`</b>) — Called from the RTC tick to age PWM feedback and motion-progress timers


<b>Important:</b> Use only the public APIs from the `stepper.h` and `position_control.h` files so as not to alter the library functionality in any way. The position control layer is a wrapper (more abstract) layer over the stepper layer. This application uses only APIs from the position control layer.

### Configurable Parameters

<br>• <b>`R`</b> — Motor resistance measured phase-to-phase, expressed in ohms
<br>• <b>`I_OUT`</b> — Motor output current limit, expressed in milliamperes
<br>• <b>`STEP_SIZE`</b> — Motor number of electrical degrees per full-step
<br>• <b>`KV`</b> — Constant used for Back-Electromotive Force (BEMF) compensation, provided by the data sheet of the motor
<br>• <b>`STEP_SIZE`</b> — Enables or disables the current flow through the motor coils when there is no movement. This parameter is used for power savings.
<br>• <b>`STEPPING_MODE`</b> — Switches between Full-Step, Half-Step or Micro-Step modes
<br>• <b>`ADC_VREF`</b> — The voltage reference (this application has a 5V logic)
<br>• <b>`K_VBUS`</b> — The voltage divider, used to scale V<sub>BUS</sub> so as to measure it with the `ADC_VREF` logic, which is dependent on the power board
<br>• <b>`PWM_MIN_FREQ_HZ`</b> — Minimum expected frequency of the inductive sensor PWM signal
<br>• <b>`PWM_MAX_FREQ_HZ`</b> — Maximum expected frequency of the inductive sensor PWM signal
<br>• <b>`PWM_MIN_DUTY_PERMILLE`</b> — The minimum (0) position. For this application, the minimum position is set to 10% duty cycle and measured from the inductive sensor.
<br>• <b>`PWM_MAX_DUTY_PERMILLE`</b> — The maximum travelling position. For this application, the maximum position is set to 90% duty cycle and measured from the inductive sensor.
<br>• <b>`MAX_TRAVEL_MM`</b> — Maximum travel distance of the belt, expressed in millimeters
<br>• <b>`STEPS_PER_MM`</b> — The number of motor steps executed per millimeter
<br>• <b>`BUTTON_TRAVEL_MM `</b> — Maximum travel distance for an object unloaded from the belt, expressed in millimeters
<br>• <b>`POSITION_TOLERANCE_STEPS`</b> — If the new target position has a displacement from the current position smaller than this value, then do not move the motor. It is used as a dead-band.
<br>• <b>`POSITION_ARRIVED_STEPS`</b> — If the current position has a displacement from the target position smaller than this value, then stop the motor. It is considered that the motor achieved the desired position if the error is smaller than this value.
<br>• <b>`DEFAULT_MAX_SPEED_DPS`</b> — Represents the electrical speed of the motor, expressed in number of electrical degrees per second
<br>• <b>`DEFAULT_ACCEL_DPS2`</b> — Represents acceleration value, expressed in number of electrical degrees per square second
<br>• <b>`DEFAULT_DECEL_DPS2`</b> — Represents deceleration value, expressed in number of electrical degrees per square second

<br> If the initial values are maintained, the motor will operate, but its performance may not be optimal. However, the above settings provide a good starting point for further tuning to meet the requirements of a custom application.

### Application Interrupt Window Time

<br><img src="images/interrupt_window_time.png">

Interrupt Service Routines (ISRs) used by the application:

1. Stepper timer interrupt: 50 μs period - Handles motor time base and updates a time flag
2. Inductive timer interrupt: 20 μs period — Handles absolute position sensing and samples the PWM input pin from the inductive sensor
3. Button timer interrupt: 1 ms period — Handles button status

### Motor Drive Sequence

<h4> Micro-Step Mode </h4>

For smoother motion and a more precise positioning, the driving waveform is an approximation of a sinewave. In the current implementation, the 1.8 degrees precision of the full-step is divided into 32 micro-steps, resulting in a micro-stepping precision of 0.05625 electrical degrees per step.

<br> Ideal waveforms of the current that flows through the coils:

<br><img src="images/microstep.png">

For more details, refer to [AVR EB Stepper Example Code on GitHub](https://github.com/microchip-pic-avr-examples/avr16eb32-stepper-drive-mplab-mcc).

### Linear Inductive Sensor Asolute Position

<br> The PWM-output variant of the LX34211 linear inductive sensor represents the measured target position as the duty cycle of its output signal.

<br> The duty cycle calculation from the PWM input requires measuring the following parameters:

<br><img src="images/equation1.png">

<br>The duty cycle is then converted to position using the calibrated minimum and maximum duty cycle values:

<br><img src="images/equation2.png">

<br> D is the measured duty cycle. Therefore, a lower duty cycle corresponds to one end of the sensor range, while a higher duty cycle corresponds to the other end, according to the device configuration and calibration.

<h4> Absolute Position Calculation Flowchart </h4>

<br><img src="images/pwm_input_flowchart.png">

## Results

The image below presents a capture of the US-17HS4401S stepper motor, in Micro-Step mode.<br>
Oscilloscope traces:

* (Blue Trace) Phase Voltage for one end of coil A — Referenced to ground
* (Yellow Trace) Phase Voltage for the other end of coil A — Referenced to ground
* (Green Trace) Phase Current through coil A — Current probe direction from the motor towards the board

|      Mode           |Supply Voltage [V]| Current Consumption RMS [A] | e-RPM    |
|:-------------------:|:----------------:|:---------------------------:|:--------:|
|     **PWM**         |     24           |     1.41                    |   300    |

<br><img src="images/microstep_capture.png">

## Summary

<br>This project provides support for spinning a stepper motor using the Micro-Step mode in an open-loop configuration, and also providing feedback from the linear inductive sensor to acquire the absolute position and control the motor in a closed-loop configuration. The control algorithm is straightforward and robust, with eight available PWM output channels, an ADC, and general applicability on a variety of low-end MCUs that have few timer capabilities
