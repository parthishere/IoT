# ecen5823-f22-assignment 6

# 
## Overview

This project implements an embedded system timer management solution designed for low energy consumption. project operates across all energy modes (EM0, EM1, EM2, and EM3) .It uses the capabilities of Low Energy Timers (LETIMERs) and manages oscillator sources and interrupt service routines to create an efficient, embedded application. The project is to demonstrate efficient use of hardware timers in different energy modes, for systems where power consumption is a critical factor.

## Technical Details

- **LETIMER (Low Energy Timer):** Configured for periodic wake-ups in low-energy modes to perform tasks such as sensor reading.
- **I2C Communication:** Facilitates communication with the SI7021 temperature sensor, handling data transmission and reception.
- **GPIO:** Manages general-purpose input/output pins for signaling and control purposes, such as indicating system status via LEDs.
- **State machine Scheduler:** Implements state machines for managing complex workflows, such as sensor data acquisition and processing, enhancing system organization and efficiency.
- **Interrupt based approach:** Shifts from polling to interrupt-based event management for real-time responsiveness and lower power consumption.
- **Oscillator Configuration:** Manages clock sources for the system and peripherals, ensuring optimal power usage.
- **Power Management:** Integrates with the device's power management to enter and exit low energy modes based on system activity.

### Temperature Sensor Configuration

The SI7021 temperature sensor is interfaced through the I2C Serial Protocol Module (I2CSPM). For the sensor's startup and data transfer characteristics, an initial delay of 80ms is implemented upon startup, followed by a 10.8s transfer delay.

- **Interrupt-Based Delays:** Improved accuracy in sensor startup and data transfer timings, utilizing LETIMER-based interrupts instead of while loop delays to read the I2C readings. Used state machine for event based delay approach for much less power consumption

### Scheduler and State Machines


The scheduler has been upgraded to manage a broader range of events with enhanced precision. State machines coordinate the sequence of operations, from initiating sensor communication to processing and logging temperature readings.


### Scheduler Functions

- **`schedulerSetEventUF`**: Flags the LETIMER underflow event, initiating a temperature reading.
- **`schedularSetEventCOMP1`** and **`schedularSetEventI2C`**: Used for comp1 interrupt and I2C transfer complete events in the schedular
- **`getNextEvent`**: Retrieves and prioritizes pending events, focusing on the LETIMER UF event for processing.

### Temperature Reading Process

1. **Initialization State:** The system initializes peripherals, including LETIMER for timing functions, I2C for sensor communication, and GPIO for user interface signals. This setup phase ensures all components are configured for low-power operation.

2. **Idle State:** In this state, the system awaits an event trigger, such as a timer expiration or an external interrupt. The primary objective is to conserve power by remaining in a low-energy mode until a specific condition necessitates action.

3. **Sensor Activation and Data Acquisition:** Upon receiving a timer event, the system transitions to a state where it activates the sensor and prepares for data acquisition. This involves configuring the I2C interface and initiating communication with the SI7021 sensor.

4. **Data Processing:** After successfully acquiring data from the sensor, the system processes this information. This could involve calculating temperature readings, storing data, or preparing data packets for transmission.

5. **Communication:** If the application logic requires, the system may enter a communication state, where it transmits processed data to another system component or an external interface.

6. **Return to Idle:** Completing the task, the system transitions back to the Idle state, ready to conserve power while waiting for the next event trigger.

## Project Flow

The project starts by initializing microcontroller peripherals and setting up the scheduler. It then enters a continuous loop, waiting for events like LETIMER underflows to perform actions such as reading temperature data. This process demonstrates the project's ability to operate in different energy modes while performing its primary function of temperature monitoring.


1. **Initialization:** At startup, the system initializes all necessary hardware components. This includes configuring the Low Energy Timer (LETIMER) for scheduled operations, setting up the I2C interface for sensor communication, and preparing any required General-Purpose Input/Output (GPIO) pins for indicators or controls. Initialization ensures that each component operates with optimal settings for low power consumption.

2. **Idle State:** After initialization, the system enters an idle state, where it consumes minimal power. It remains in this state until triggered by an external event, such as a timer expiry. The idle state is critical for conserving energy between active periods.

3. **Timer Event Handling:** Upon a timer event (e.g., LETIMER underflow), the system transitions from the idle state to an active state. The timer event signifies it’s time to perform a scheduled task, such as reading data from the temperature sensor.

4. **Sensor Data Acquisition:** In this state, the system activates the I2C interface to communicate with the SI7021 temperature sensor. It sends a command to the sensor to initiate a temperature or humidity reading. The system may wait for an acknowledgment or data from the sensor, depending on the sensor's operation mode and the communication protocol.

5. **Data Processing:** Once the sensor data is acquired, the system processes this data. Processing could involve converting raw sensor values into meaningful temperature or humidity readings, applying calibration, or preparing the data for storage or transmission.

6. **Communication or Storage:** If the application requires, the processed data is either transmitted to another system component or external device via communication interfaces or stored in memory for later retrieval.

7. **Return to Low Power State:** Completing the active tasks, the system transitions back to a low-power state. It re-enters the idle state or a similar low-energy mode to conserve power, waiting for the next scheduled event or external trigger to initiate the cycle again.

## Building and Running

comment out modes for changing low power modes of the board defined in app.h

