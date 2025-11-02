Please include your answers to the questions below with your submission, entering into the space below each question
See [Mastering Markdown](https://guides.github.com/features/mastering-markdown/) for github markdown formatting if desired.

_Be sure to take measurements with logging disabled to ensure your logging logic is not impacting current/time measurements._

_Please include screenshots of the profiler window detailing each current measurement captured. See the file Instructions to add screenshots in assignment.docx in the ECEN 5823 Student Public Folder._

## Measurement Results

### 1. Provide screen shot verifying the Advertising period matches the values required for the assignment.

- **Description:** The Minimum and Maximum advertising intervals are configured to 400 units (each unit equals 0.625 ms), resulting in both the minimum and maximum advertising periods being set to 250 ms. This configuration is validated through the code settings and observations made using the energy profiler tool.
- **Result:** 
   <br>Screenshot:
   Energy profiler showing the advertising period for the Gecko at 250 ms:
   ![advertising_period](./screenshots/assignment5/advertizement.png)

   Code snippet setting the advertising interval:
   ![advertising_period_code1](./screenshots/assignment5/advertizement_params_code.png)
   ![advertising_period_code2](./screenshots/assignment5/advertizement_params_code2.png)

### 2. What is the average current between advertisements - i.e. when the MCU is sleeping in EM2. (Don't measure an interval with a LETIMER UF event)?

- **Description:** The average current consumption between advertising events measures approximately 1.17 µA, consumption in EM2 sleep mode.
- **Result:** 1.17uA
   <br>Screenshot: 
   ![avg_current_between_advertisements](./screenshots/assignment5/advertizement_off_time.png)

### 3. What is the peak current of an advertisement?

- **Description:** Peak current of advertizement is around 24.90mA. We can see the peak current when we click the instantaneous moment in the energy profiler
- **Result:** 24.90mA
   <br>Screenshot:  
   ![peak_current_of_advertisement](./screenshots/assignment5/peak_advertisement.png)

### 4. Provide screen shot showing the connection interval setting. Does the connection interval match the values you requested in your slave(server) code, or the master's(client) values?.

- **Description:** We can see the connection setting in the screenshots and here is the setting that I used for connection 

```
// Connection interval for BLE in units of 1.25ms.
// CON_INTERVAL of 60 translates to 75ms (60 * 1.25ms = 75ms).
#define CON_INTERVAL 60

// Connection latency for BLE.
// Defines the number of connection events the slave can skip.
// CON_LATENCY of 4 means the slave device can skip up to 4 connection intervals.
#define CON_LATENCY 4

// Supervision timeout for BLE in units of 10ms.
// CON_TIMEOUT of 400 translates to 4 seconds (76 * 10ms = 760ms > 750ms).
// #define CON_TIMEOUT ((1 + CON_LATENCY) * CON_INTERVAL * 2) = 750ms
#define CON_TIMEOUT 76

// Maximum length of the connection event in BLE.
// MAX_CE_LEN set to 0xFFFF indicates no specific maximum length,
// allowing for the longest possible connection events.
#define MAX_CE_LEN 0xFFFF
```

- **Result:**
   <br>Screenshot:
   below screenshot is of getting sl_bt_evt_connection_parameters_id event in the state machine and logging the values from the server , we can see that the screenshots shows multiple time connection parameters changes, that is because of server not accepting the changes and setting default values for connection parameters
   ![connection_interval_event_log](./screenshots/assignment5/connection_event.png)

   here is the code that shows paramters that I set in sl_bt_set_connection_params()
   ![connection_interval_code1](./screenshots/assignment5/connection_params_code.png)
   ![connection_interval_code2](./screenshots/assignment5/connection_params_code2.png)

   we get sl_bt_set_connection_params event and for some times when slave requests the server about the latency and other parameters we can see the connection interval change in the energy profiler but after some time server defaults to the connection parameters (45ms for my android and 30ms for my IOS)

   reason is server accepts the changes of connection parameters we client can just send the request to change the parameters but its up to server to accept the changes.
   

### 5. What is the average current between connection intervals - i.e. when the MCU is sleeping in EM2. (Don't measure an interval with a LETIMER UF event)?

- **Description:** Average current between connection intervals is around 760nA (nano amps)
- **Result:** 760nA (connection interval 30ms)
   <br>Screenshot: 
   ![avg_current_between_connection_intervals](./screenshots/assignment5/connection_off.png)

### 6. If possible, provide screen shot verifying the slave latency matches what was reported when you logged the values from event = gecko_evt_le_connection_parameters_id.

- **Description:**
- **Result:**
   <br>Screenshot:  
   When setting up a connection using sl_bt_set_connection_params(), the initial parameters indicate an attempt to negotiate the connection settings between a server and a client. This process is observed through an energy profiler, where the connection latency, or the time interval between data exchanges, initially appears as 75ms. This indicates the devices are negotiating the parameters for a suitable connection rate. However, after a period, this latency adjusts to a default value preset by the server—45ms for Android devices and 30ms for iOS devices
   ![connection_interval_energy_profiler](./screenshots/assignment5/connection_params.png)

   Initially, the device operates with a slave latency of 4, implying it can miss up to four consecutive connection events without jeopardizing the connection's stability. This behavior is captured by the energy profiler showing a 375ms interval between connection events. Given this interval and considering the slave latency, the calculation for the connection interval is as follows: 375ms divided by (1 + slave latency of 4) equals a 75ms connection interval. This calculation matches the observed data, confirming the initial setup.
   ![connection_interval_4_hops](./screenshots/assignment5/connection_params_4hops.png)


   After some time server defaults to below paramters.
   LATENCY = 45ms (android)
   SLAVE_LATENCY = 0 // no connection drop
   TIMEOUT = 5000ms (android)
   so after changing to default parameters we can see no connection drop (slave latency 0) and connection interval 45ms
   ![default_connectin](./screenshots/assignment5/default_con.png)
