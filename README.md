# PIC16F877A_project_part_2

A hands-on embedded systems development portfolio using the **PIC16F877A microcontroller**, Embedded C, MPLAB X IDE, XC8 compiler, and Proteus Design Suite.

This repository documents practical embedded systems experiments covering ADC, PWM, DC motor control, servo positioning, ultrasonic sensing, timeout handling, CCP1 capture, timer interrupts, and UART serial communication.

The goal of this project collection is to build a strong foundation in microcontroller programming, peripheral interfacing, hardware simulation, and real-world embedded system design.

---

## Table of Contents

| Project | Title | Main Concepts | Source File | Proteus |
|---|---|---|---|---|
| [11](#project-11--potentiometer-based-dc-motor-speed-control) | Potentiometer-Based DC Motor Speed Control | ADC, PWM, CCP1 | [`Potentiometer_Controlled_DC_Motor_Speed.c`](project_11/project_11.X/Potentiometer_Controlled_DC_Motor_Speed.c) | [`project_11.pdsprj`](project_11/project_11.pdsprj) |
| [12](#project-12--soft-start-dc-motor) | Soft Start DC Motor | PWM, Gradual Ramp Up/Down | [`DC_Motor_Soft_Start.c`](project_12/project_12.X/DC_Motor_Soft_Start.c) | [`project_12.pdsprj`](project_12/project_12.pdsprj) |
| [13](#project-13--single-button-motor-direction-control) | Single-Button Motor Direction Control | GPIO, H-Bridge, Debouncing | [`Reverse_Motor_with_One_Button.c`](project_13/project_13.X/Reverse_Motor_with_One_Button.c) | [`Project_13.pdsprj`](project_13/Project_13.pdsprj) |
| [14](#project-14--servo-motor-position-control) | Servo Motor Position Control (Mini Gate) | Pulse-Width Control, GPIO | [`Servo_Control_Position_Mini_Gate.c`](project_14/project_14.X/Servo_Control_Position_Mini_Gate.c) | Not yet saved |
| [15](#project-15--ultrasonic-distance-measurement) | Ultrasonic Distance Measurement | HC-SR04, Timer1, 16x2 LCD | [`Ultrasonic_Distance_Measurement.c`](project_15/project_15.X/Ultrasonic_Distance_Measurement.c) | [`Project_15.pdsprj`](project_15/Project_15.pdsprj) |
| [16](#project-16--no-echo-keep-your-program-running) | No Echo? Keep Your Program Running | Timer1 Timeout, Defensive Coding | [`No_Echo.c`](project_16/project_16.X/No_Echo.c) | [`Project_16.pdsprj`](project_16/Project_16.pdsprj) |
| [17](#project-17--signal-frequency-measurement) | Signal Frequency Measurement | CCP1 Capture, Timer1, Interrupts | [`Frequency_Counter.c`](project_17/project_17.X/Frequency_Counter.c) | [`Project_17.pdsprj`](project_17/Project_17.pdsprj) |
| [19](#project-19--digital-stopwatch-using-timer-interrupts) | Digital Stopwatch Using Timer Interrupts | Timer1 Interrupts, Button Control, LCD | [`Digital_Stopwatch.c`](project_19/project_19.X/Digital_Stopwatch.c) | [`Project_19.pdsprj`](project_19/Project_19.pdsprj) |
| [21](#project-21--uart-baud-rate-test) | UART Baud Rate Test | Hardware UART, `SPBRG`, Virtual Terminal | [`Baud_Rate.c`](project_21/project_21.X/Baud_Rate.c) | [`Project_21.pdsprj`](project_21/Project_21.pdsprj) |

---

## Hardware and Software Requirements

### Hardware

- PIC16F877A microcontroller
- 20 MHz crystal oscillator
- 22 pF capacitors
- 16×2 LCD display (`LM016L` in Proteus)
- L293D motor driver
- DC geared motors
- SG90 servo motor
- HC-SR04 ultrasonic sensor
- Push buttons
- 10 kΩ potentiometers and pull-up resistors
- Signal generator (for CCP1 capture testing)
- Virtual Terminal / USB-to-TTL adapter (for UART testing)
- External power supply where required

### Software and Development Tools

| Tool | Purpose |
|---|---|
| MPLAB X IDE 6.35 | Microcontroller development |
| XC8 Compiler 3.10 | C compilation |
| Proteus 8.13 | Circuit design and simulation |
| Git | Version control |
| GitHub | Project hosting and documentation |

- **Microcontroller:** PIC16F877A
- **Oscillator Frequency:** 20 MHz (`_XTAL_FREQ 20000000UL`)
- **Configuration Bits:** `FOSC = HS`, `WDTE = OFF`, `PWRTE = ON`, `BOREN = ON`, `LVP = OFF`, `CPD = OFF`, `WRT = OFF`, `CP = OFF`
- **Programming Language:** Embedded C
- **Compiler:** XC8

---

## Project Documentation

### Project 11 – Potentiometer-Based DC Motor Speed Control

**Objective:** Control the speed of a DC motor using a potentiometer connected to the PIC16F877A.

#### Working Principle

The potentiometer feeds an adjustable analog voltage into `RA0/AN0`. The ADC module reads the 10-bit value (`0–1023`, right-justified, `ADCON1 = 0x8E`, `ADCON0 = 0x81`, `Fosc/32`) and scales it to a PWM duty value (`0–500`). The CCP1 module outputs PWM (`PR2 = 124`, Timer2 prescaler `1:4`, ~10 kHz at 20 MHz) to the L293D Enable pin to regulate motor speed in the forward direction.

#### Hardware Connections

| Component | PIC16F877A / Driver |
|---|---|
| Potentiometer output | `RA0 / AN0` |
| PWM output (L293D `EN1`) | `RC2 / CCP1` |
| Motor direction `IN1` | `RB0` |
| Motor direction `IN2` | `RB1` |
| DC Motor | L293D `OUT1` / `OUT2` |

#### Concepts Learned

- Analog-to-Digital Conversion (ADC)
- PWM generation and duty-cycle scaling
- CCP1 and Timer2 module configuration
- DC motor speed control via L293D

**Expected Result:** Rotating the potentiometer smoothly varies the DC motor speed.

![Project 11 Simulation](project_11/simulation.png)

---

### Project 12 – Soft Start DC Motor

**Objective:** Implement gradual acceleration and deceleration of a DC motor instead of jumping immediately between stopped and full speed.

#### Working Principle

The PIC16F877A drives the L293D Enable pin using CCP1 PWM (`PR2 = 124`, Timer2 prescaler `1:4`). In the main loop, the firmware automatically performs a continuous cycle:

1. Ramp duty cycle up from `0` to `500` in steps of `5` every `50 ms` (~5 s soft start).
2. Hold full speed (`duty = 500`) for `3000 ms`.
3. Ramp duty cycle down from `500` to `0` in steps of `5` every `50 ms` (~5 s gradual stop).
4. Remain stopped (`duty = 0`) for `2000 ms` before repeating.

#### Hardware Connections

| Component | PIC16F877A / Driver |
|---|---|
| Motor PWM (L293D `EN1`) | `RC2 / CCP1` |
| Motor direction `IN1` | `RB0` |
| Motor direction `IN2` | `RB1` |
| DC Motor | L293D `OUT1` / `OUT2` |

#### Concepts Learned

- PWM duty-cycle ramping
- Gradual motor acceleration and deceleration
- Timer2 / CCP1 configuration
- L293D motor driver interfacing

**Expected Result:** The motor continuously accelerates smoothly to full speed, runs briefly, decelerates smoothly to a stop, and pauses before repeating.

![Project 12 Simulation](project_12/simulation.png)

---

### Project 13 – Single-Button Motor Direction Control

**Objective:** Toggle a DC motor between forward and reverse rotation using a single push button.

#### Working Principle

The PIC16F877A monitors an active-LOW push button on `RB2` (with an external 10 kΩ pull-up resistor; internal pull-ups disabled via `OPTION_REGbits.nRBPU = 1`). When pressed (with a `40 ms` debounce delay), the controller stops the motor for `500 ms` to avoid abrupt reversal stress, then toggles `IN1`/`IN2` to reverse the motor direction and waits for button release.

#### Hardware Connections

| Component | PIC16F877A / Driver |
|---|---|
| Direction input `IN1` | `RB0` |
| Direction input `IN2` | `RB1` |
| Direction button (active LOW, ext. 10 kΩ pull-up) | `RB2` |
| L293D `EN1` | `RC2` |
| DC Motor | L293D `OUT1` / `OUT2` |

#### Concepts Learned

- GPIO input and output
- H-bridge direction control
- Safe motor reversal delay
- Software button debouncing

**Expected Result:** Each button press briefly stops the motor and switches it between forward and reverse direction.

![Project 13 Simulation](project_13/simulation.png)

---

### Project 14 – Servo Motor Position Control

**Objective:** Control the angular position of an SG90 servo motor (mini gate style) using a push button and the PIC16F877A.

#### Working Principle

The firmware generates software-timed servo control pulses on `RC2` (pulse units of ~10 µs followed by an `18 ms` low period, repeated 50 times per position move). Each press of the button on `RB2` cycles the servo through three target angles:

| Pulse Units | Approximate Pulse Width | Target Position |
|---|---|---|
| `100` | ~1.0 ms | 0° |
| `150` | ~1.5 ms | 90° |
| `200` | ~2.0 ms | 180° |

#### Hardware Connections

| Component | PIC16F877A |
|---|---|
| Servo signal | `RC2` |
| Servo `VCC` | +5V |
| Servo `GND` | GND |
| Push button (active LOW, ext. 10 kΩ pull-up) | `RB2` |

#### Concepts Learned

- Servo motor interfacing
- Pulse-width control
- Software timing loops and delays
- Multi-state button input handling

**Expected Result:** Pressing the button steps the servo through 0° → 90° → 180° → 0°.

> **Note:** The Proteus schematic (`.pdsprj`) for Project 14 is not yet saved in this folder; the simulation screenshot below captures the circuit layout.

![Project 14 Simulation](project_14/simulation.png)

---

### Project 15 – Ultrasonic Distance Measurement

**Objective:** Measure the distance of nearby objects using an HC-SR04 ultrasonic sensor and display the reading on a 16×2 LCD.

#### Working Principle

The PIC16F877A sends a `10 µs` trigger pulse to the HC-SR04 `TRIG` pin and uses Timer1 (`1:1` prescaler, `0.2 µs` per tick at 20 MHz) to time the `ECHO` HIGH pulse. Loop-based timeouts and `TMR1IF` overflow checks prevent hangs and return `999` (`No Echo Detected`) on failure. Distance is calculated from Timer1 ticks using:

$$\text{Distance (cm)} = \frac{\text{Echo Time (}\mu\text{s)}}{58} = \frac{\text{ticks} \times 10}{290}$$

#### Hardware Connections

**HC-SR04**

| Sensor | PIC16F877A |
|---|---|
| `TRIG` | `RB1` |
| `ECHO` | `RB2` |
| `VCC` | +5V |
| `GND` | GND |

**16×2 LCD (4-bit mode)**

| LCD | PIC16F877A |
|---|---|
| `RS` | `RD0` |
| `EN` | `RD1` |
| `D4–D7` | `RD4–RD7` |
| `RW` | GND |

#### Concepts Learned

- Ultrasonic sensing with HC-SR04
- Timer1 configuration (`0.2 µs`/tick resolution)
- Pulse-width measurement and unit conversion
- 4-bit 16×2 LCD interfacing

**Expected Result:** The measured distance (in cm) is displayed on the 16×2 LCD.

![Project 15 Simulation](project_15/simulation.png)

---

### Project 16 – No Echo? Keep Your Program Running

**Objective:** Improve ultrasonic distance measurement reliability with deterministic Timer1-based timeout handling.

#### Problem Addressed

If an HC-SR04 fails to respond (sensor disconnected, out of range, or `ECHO` stuck LOW/HIGH), blocking `while(ECHO == ...)` loops can freeze the entire microcontroller.

#### Working Principle

This project reuses the Project 15 hardware connections and replaces loop-counter timeouts with a Timer1 hardware timeout (`TIMEOUT_TICKS = 50000UL`, i.e., `10 ms` at `0.2 µs`/tick) for both waiting on `ECHO` rising and measuring `ECHO` HIGH duration. If a timeout occurs, the routine exits cleanly, displays `NO ECHO DETECTED` on line 1 and `System Running  ` on line 2, and continues sampling after `100 ms`.

#### Hardware Connections

Same HC-SR04 (`RB1`, `RB2`) and 16×2 LCD (`RD0`, `RD1`, `RD4–RD7`) connections as [Project 15](#project-15--ultrasonic-distance-measurement).

#### Concepts Learned

- Timer-based timeout handling
- Defensive embedded programming
- Fault detection for external sensors
- Preventing indefinite blocking waits

**Expected Result:** The program keeps running and displays `NO ECHO DETECTED` whenever no valid echo is returned.

![Project 16 Simulation](project_16/simulation.png)

---

### Project 17 – Signal Frequency Measurement

**Objective:** Measure the frequency of an incoming digital signal using the PIC16F877A CCP1 Capture module and Timer1.

#### Working Principle

The CCP1 module is configured to capture Timer1 values on every rising edge (`CCP1CON = 0x05`) on `RC2/CCP1`, with Timer1 using a `1:8` prescaler (`T1CON = 0x30`, `1.6 µs`/tick at 20 MHz, i.e., 625,000 Hz tick rate). The interrupt service routine computes the tick difference between consecutive rising edges, and the main loop atomically copies `measured_ticks` (briefly disabling `GIE`) and calculates:

$$\text{Frequency (Hz)} = \frac{625000}{\text{ticks}}$$

#### Hardware Connections

| Component | PIC16F877A |
|---|---|
| Signal Generator `OUT` | `RC2 / CCP1` |
| Signal Generator `GND` | Common GND |
| 16×2 LCD (`RS`, `EN`, `D4–D7`) | `RD0`, `RD1`, `RD4–RD7` |

#### Concepts Learned

- CCP1 Capture Mode on rising edges
- Timer1 prescaler configuration (`1:8`)
- Interrupt-driven period measurement
- Atomic variable sharing between ISR and main loop
- Frequency calculation and LCD formatting

**Expected Result:** The LCD displays `FREQUENCY METER` on line 1 and the measured frequency (`FREQ: <value> Hz`) on line 2.

---

### Project 19 – Digital Stopwatch Using Timer Interrupts

**Objective:** Build a digital stopwatch with `START`, `STOP`, and `RESET` controls using Timer1 interrupts and a 16×2 LCD.

#### Working Principle

Timer1 is configured with a `1:2` prescaler (`T1CON = 0x10`) and reloaded with `0xEC78` inside the interrupt service routine to generate periodic ticks. When `running == 1`, the ISR increments the stopwatch counters, while the main loop handles debounced push buttons (`30 ms` delay) and takes an interrupt-safe snapshot of the time before updating the LCD in `MM:SS.CC` format.

#### Features

- **START (`RB0`):** Starts or resumes time counting.
- **STOP (`RB1`):** Pauses the stopwatch.
- **RESET (`RB2`):** Stops and resets the time counters to `00:00.00`.

#### Hardware Connections

**Push Buttons** (internal PORTB weak pull-ups enabled via `nRBPU = 0`, active LOW; external 10 kΩ pull-ups also shown in simulation)

| Button | PIC16F877A |
|---|---|
| `START` | `RB0` |
| `STOP` | `RB1` |
| `RESET` | `RB2` |

**16×2 LCD**

| LCD | PIC16F877A |
|---|---|
| `RS` | `RD0` |
| `EN` | `RD1` |
| `D4–D7` | `RD4–RD7` |
| `RW` | GND |

#### Concepts Learned

- Timer1 interrupt setup and reload values
- Interrupt Service Routines (ISRs)
- Atomic snapshots of `volatile` multi-byte shared variables
- Button debouncing and pull-up resistors
- Real-time LCD formatting (`MM:SS.CC`)

**Expected Result:** The LCD displays and updates elapsed stopwatch time in `MM:SS.CC` format.

![Project 19 Simulation](project_19/simulation.png)

---

### Project 21 – UART Baud Rate Test

**Objective:** Demonstrate hardware UART serial transmission on the PIC16F877A and observe the effect of matching vs mismatched baud rates.

#### Working Principle

The firmware initializes the EUSART module in asynchronous high-speed mode (`SYNC = 0`, `BRGH = 1`) and calculates the baud-rate generator register as:

$$\text{SPBRG} = \frac{F_{\text{OSC}}}{16 \times \text{Baud Rate}} - 1$$

It executes two sequential tests against a receiver configured for `9600` bps:

1. **Test 1 (`9600` bps):** Transmits readable confirmation messages (`TEST 1: CORRECT BAUD RATE`, `HELLO ABIN!`, `UART COMMUNICATION OK`).
2. **Test 2 (`4800` bps):** Re-initializes UART to a mismatched baud rate and transmits text repeatedly (`TEST 2: WRONG BAUD RATE`, `THIS TEXT MAY APPEAR CORRUPTED`, `CHECK BAUD RATE!`) to show framing/baud-rate corruption on the Virtual Terminal.

#### Hardware Connections

| Component | PIC16F877A |
|---|---|
| Virtual Terminal `RXD` | `RC6 / TX` |
| Virtual Terminal `TXD` | `RC7 / RX` |

#### Concepts Learned

- Asynchronous UART initialization (`TXSTA`, `RCSTA`, `SPBRG`)
- High-speed baud-rate calculation (`BRGH = 1`)
- Polling `TXIF` for serial character transmission
- Diagnosing baud-rate mismatches with a Virtual Terminal

**Expected Result:** The Virtual Terminal cleanly displays the Test 1 messages at `9600` bps, followed by garbled characters once the transmitter switches to `4800` bps.

![Project 21 Simulation](project_21/simulation.png)

---

## Development and Simulation Workflow

Each project follows a practical embedded systems workflow:

1. Design the circuit in Proteus.
2. Write the Embedded C program in MPLAB X IDE.
3. Compile using XC8 to generate the `.hex` file.
4. Load the `.hex` file into the PIC16F877A in Proteus.
5. Run the simulation and verify outputs (motors, LCD, Virtual Terminal).
6. Debug hardware connections and firmware logic.
7. Document the implementation and push updates to GitHub.

---

## Repository Structure

```text
PIC16F877A_project_part_2/
├── project_11/
│   ├── project_11.X/
│   │   ├── Potentiometer_Controlled_DC_Motor_Speed.c
│   │   ├── Makefile
│   │   └── nbproject/
│   ├── project_11.pdsprj
│   └── simulation.png
├── project_12/
│   ├── project_12.X/
│   │   ├── DC_Motor_Soft_Start.c
│   │   ├── Makefile
│   │   └── nbproject/
│   ├── project_12.pdsprj
│   └── simulation.png
├── project_13/
│   ├── project_13.X/
│   │   ├── Reverse_Motor_with_One_Button.c
│   │   ├── Makefile
│   │   └── nbproject/
│   ├── Project_13.pdsprj
│   └── simulation.png
├── project_14/
│   ├── project_14.X/
│   │   ├── Servo_Control_Position_Mini_Gate.c
│   │   ├── Makefile
│   │   └── nbproject/
│   └── simulation.png
├── project_15/
│   ├── project_15.X/
│   │   ├── Ultrasonic_Distance_Measurement.c
│   │   ├── Makefile
│   │   └── nbproject/
│   ├── Project_15.pdsprj
│   └── simulation.png
├── project_16/
│   ├── project_16.X/
│   │   ├── No_Echo.c
│   │   ├── Makefile
│   │   └── nbproject/
│   ├── Project_16.pdsprj
│   └── simulation.png
├── project_17/
│   ├── project_17.X/
│   │   ├── Frequency_Counter.c
│   │   ├── Makefile
│   │   └── nbproject/
│   └── Project_17.pdsprj
├── project_19/
│   ├── project_19.X/
│   │   ├── Digital_Stopwatch.c
│   │   ├── Makefile
│   │   └── nbproject/
│   ├── Project_19.pdsprj
│   └── simulation.png
├── project_21/
│   ├── project_21.X/
│   │   ├── Baud_Rate.c
│   │   ├── Makefile
│   │   └── nbproject/
│   ├── Project_21.pdsprj
│   └── simulation.png
├── .gitignore
└── README.md
```

---

## Learning Outcomes

Through these projects, the following embedded systems concepts are explored:

- Microcontroller architecture and GPIO programming
- Analog-to-Digital Conversion (ADC)
- PWM generation and DC motor speed/direction control
- CCP1 module (PWM and Capture modes)
- Servo motor interfacing
- Ultrasonic sensor interfacing with timeout handling
- Timer1 and Timer2 configuration
- Interrupt-driven programming and safe ISR data sharing
- UART serial communication and baud-rate configuration
- 4-bit 16×2 LCD interfacing
- Hardware simulation and debugging in Proteus

---

## Future Development

Planned improvements include:

- Adding the Proteus schematic file for Project 14 and simulation screenshots for Project 17.
- More advanced sensor integration and multi-sensor embedded systems.
- Autonomous robot development.
- STM32 microcontroller projects.
- Real hardware testing and PCB development.
- Integration with robotics and IoT applications.

---

**Author:** Abin Jose  
**Focus:** Embedded Systems | Robotics | Microcontrollers | C Programming  
**Platform:** PIC16F877A

This repository is part of an ongoing practical learning journey toward developing real-world embedded systems and robotics applications.