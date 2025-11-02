Please include your answers to the questions below with your submission, entering into the space below each question
See [Mastering Markdown](https://guides.github.com/features/mastering-markdown/) for github markdown formatting if desired.

*Be sure to take measurements with logging disabled to ensure your logging logic is not impacting current/time measurements.*

*Please include screenshots of the profiler window detailing each current measurement captured.  See the file Instructions to add screenshots in assignment.docx in the ECEN 5823 Student Public Folder.* 
## Measurement Results

### 1. What is the average current per period? (Remember, once you have measured your average current, average current is average current over all time. Average current doesn’t carry with it the units of the timespan over which it was measured).

- **Description:** This value represents the average current consumption over a complete cycle of operation, not tied to a specific time interval.
- **Result:** 44.27uA
   <br> 
   ![Avg_current_per_period](./screenshots/assignment4/period.png)

### 2. What is the ave current from the time we sleep the MCU to EM3 until we power-on the 7021 in response to the LETIMER0 UF IRQ?

- **Description:** Measures the average current from when the MCU enters EM3 sleep mode to the activation of the SI7021 sensor due to the LETIMER0 UF IRQ.
- **Result:** 3.75uA
   <br>Screenshot: ![Avg_current_LPM_Off](./screenshots/assignment4/off.png)

### 3. What is the ave current from the time we power-on the 7021 until we get the COMP1 IRQ indicating that the 7021's maximum time for conversion (measurement) has expired.
- **Description:** Average current from time we power of the sensor to we get COMP1 interrupt for 7021's maximum time for conversion (until we get COMP1 interrupt for 10.8ms Transfer Delay, this transfer delay is for conversion expiration) is 118.49uA.
- **Result:** 118.49uA
   <br>Screenshot:  
   ![Current from Sensor Activation to Measurement Completion](./screenshots/assignment4/we_turn_on_the_sensor_to_comp1_10ms.png)
   
   Additional scenarios include:
  
   - first we start the sensor on the first peak we can see in the period image then there is 80ms delay in which our board would sleep in EM3 Then we get COMP1 interrupt for 80ms expiration.
   ![80ms Delay](./screenshots/assignment4/80ms.png)
   - Then there is we sent write initiate command and wait for si7021 to measure and convert the temperature for next reading 
   ![Post-write Initiation Waiting](./screenshots/assignment4/timer_wait_10ms.png)
   - After we get I2C transfer complete in the middle of the 10ms period and we can see that device is sleeping in EM1 mode after I2C transfer complete flag we get to see the device sleeping in EM3 mode 
   ![Post-I2C Transfer Sleep](./screenshots/assignment4/i2c_transfer_complete_write_initiate.png)
   - After we get COMP1 interrupt from the 10.8ms Delay we go further and read the temperature from the sensor by initiating read command and sending it on serial monitor. and we turn of the sensor 
   ![Overall Power-On Phase](./screenshots/assignment4/overall_on_w_sleep.png)



### 4. How long is the Si7021 Powered On for 1 temperature reading?
- **Description:**  Si7021 is on for 101.5mS for one temperature reading(from where we called sensor_enable() to turn on the sensor until we get reading on serial monitor and disable the sensor for reading) 
- **Result:** 101.5ms
   <br>Screenshot:  
   ![Si7021 Powered On Duration](./screenshots/assignment4/overall_on_w_sleep.png)

### 5. Given the average current per period from Q1, calculate the operating time of the system for a 1000mAh battery? - ignoring battery manufacturers, efficiencies and battery de-rating - just a first-order calculation.
- **Calculation:** given that it is first order calculation and assuming that battery's voltage is stable throughout the operation we can get around, 44.27uA continuos current consumption would make the life of battery 1000mA/44.27uA = 47.573 * 10^3 = 22588.66 hours = 941.19 Days
- **Result:** Approximately 22588.66 hours or 941.19 days.

### 6. How has the power consumption performance of your design changed since the previous assignment?
- **Description:** The power consumption has decreased a lot from the previous assignment due to interrupt based approach we are not continuously checking in the while loop for delay to expire we are sleeping in between that also in the last assignment we were using I2C_SPM modules which was using polling based approach for I2C transfer wheres now we are using I2C Interrupt to generate event while sleeping in EM1 for transfer to complete.
   
   Last time we were getting around **170uA** for period and in this assignment we are getting around **20-47uA**.(taken measurement multiple times and got the average result for the assignment)
![Si7021 Readings](./screenshots/assignment4/temp.png)
