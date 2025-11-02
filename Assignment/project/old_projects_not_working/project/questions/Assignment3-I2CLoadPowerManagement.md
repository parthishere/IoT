Please include your answers to the questions below with your submission, entering into the space below each question
See [Mastering Markdown](https://guides.github.com/features/mastering-markdown/) for github markdown formatting if desired.

*Be sure to take measurements with logging disabled to ensure your logging logic is not impacting current/time measurements.*


The SI7021 temperature sensor is interfaced through the I2C Serial Protocol Module (I2CSPM). For sensor's startup and data transfer, an initial delay of 80ms is implemented upon startup, followed by a **20ms** transfer delay. I have not used 10ms delay for the data transfer as I was getting some erratic behavior while reading the sensor data.

**ALL READINGS ARE TAKEN IN EM3 MODE**

*Please include screenshots of the profiler window detailing each current measurement captured.  See the file: Instructions to add screenshots in assignment.docx in the ECEN 5823 Student Public Folder.* 

## 1. What is the average current per period? (Remember, once you have measured your average current, average current is average current over all time. Average current doesn’t carry with it the units of the time-span over which it was measured).
   ### Answer: 
   Average current overall time is around 206.52uA which is measured over all time , not particular time period. Current measurement is taken in EM3 mode.
   <br>Screenshot:  
   ![Avg_current_per_period](./screenshots_assgn_3/period.png)
   
## 2. What is the ave current from the time we sleep the MCU to EM3 until we power-on the 7021 in response to the LETIMER0 UF IRQ? 
   ### Answer: 
   Current Consumption from we sleep in the EM3 mode to time we wake up MCU for next reading(on LETIMER0 UF event) is very less close to 3.22uA !
   <br>Screenshot:  
   ![Avg_current_lpmOFF](./screenshots_assgn_3/off_time.png)
   
## 3.  What is the ave current from the time we power-on the 7021 until the polled implementation of timerWaitUs() returns, indicating that the 7021's maximum time for conversion (measurement) has expired.
   ### Answer: 
   Average current of Si7021 staring to taking measurement is around 4.13mA and we can see the spikes in the waveform that indicates that polled delay uses less current and taking measurement from I2C (Si7021) uses more current.

   The another extra screenshot taken in **EM1** mode shows peaks clearly for the reading data and polling the delay

   <br>Screenshot:  
   ![Avg_current_lpmON](./screenshots_assgn_3/on_time.png)

   ![EM1s_Peaks](./screenshots_assgn_3/EM1_peaks.png)
   
## 4. How long is the Si7021 Powered On for 1 temperature reading?  
   ### Answer: 
   Si7021 is powered of for 140ms (when we call sensor_Enable() to sensor_Disable()) It is bit large due to setting transfer delay to 20ms.
   <br>Screenshot:  
   ![Time_lpmON](./screenshots_assgn_3/on_time.png)

## Temperature Reading

Output Indicated Temperature in Celsius. I have added Unit afterwards (not shown in the reading).
![Temp_read](./screenshots_assgn_3/reading.png)
