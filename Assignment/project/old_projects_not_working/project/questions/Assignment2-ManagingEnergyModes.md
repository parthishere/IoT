Please include your answers to the questions below with your submission, entering into the space below each question
See [Mastering Markdown](https://guides.github.com/features/mastering-markdown/) for github markdown formatting if desired.

**Note: All current measurements shall be taken at a 2.25 second period with an LED on-time of 175ms. All average currents should be taken at a time scale of 200mS/div. See the pop-up menu in the lower-right corner of the Energy Profiler window**

**1. Fill in the below chart based on currents measured in each energy mode, replacing each TBD with measured values.  Use the [Selecting Ranges](https://www.silabs.com/documents/public/user-guides/ug343-multinode-energy-profiler.pdf) feature of the profiler to select the appropriate measurement range.  Your measurements should be accurate to 10%**

Energy Mode | Period (ms) | LED On Time (ms) |Period average current (uA) | Average Current with LED off (uA) | Average Current with LED On (uA)
------------| ------------|------------------|----------------------------|-----------------------------------|---------------------------------
EM0         |    225      |       175        |          5010              |           5070                    |         5555
EM1         |    225      |       175        |          3500              |           3510                    |         3990
EM2         |    225      |       175        |          45.04             |           4.28                    |         498.97
EM3         |    225      |       175        |          45.27             |           4.19                    |         492.93



**2. ScreenShots**  

## ***EM0***  
Period average current    
![em0_avg_current_period][em0_avg_current_period]  
Average Current with LED ***off***  
![em0_avg_current_ledoff][em0_avg_current_ledoff]  
Average Current with LED ***on***  
![em0_avg_current_ledon][em0_avg_current_ledon]  

## ***EM1***  
Period average current    
![em1_avg_current_period][em1_avg_current_period]  
Average Current with LED ***off***  
![em1_avg_current_ledoff][em1_avg_current_ledoff]  
Average Current with LED ***on***  
![em1_avg_current_ledon][em1_avg_current_ledon]  

## ***EM2***  
Period average current  
![em2_avg_current_period][em2_avg_current_period]  
Average Current with LED ***off***  
![em2_avg_current_ledoff][em2_avg_current_ledoff]  
Average Current with LED ***on***  
![em2_avg_current_ledon][em2_avg_current_ledon]   
LED measurement - Period   
### **These are the Extra oscilloscope photos for period but we can see the period in the above photos, as selection for Average also shows time for that Average**
![em2_led_period][em2_led_period]  
LED measurement - LED on time   
![em2_led_ledOnTime][em2_led_ledOnTime]  

## ***EM3***  
Period average current    
![em3_avg_current_period][em3_avg_current_period]  
Average Current with LED ***off***  
![em3_avg_current_period][em3_avg_current_ledoff]   
Average Current with LED ***on***  
![em3_avg_current_period][em3_avg_current_ledon]   
LED measurement - Period   
### **These are the Extra oscilloscope photos for period but we can see the period in the above photos, as selection for Average also shows time for that Average**
![em3_led_period][em3_led_period]  
LED measurement - LED on time   
![em3_led_ledOnTime][em3_led_ledOnTime]  

[em0_avg_current_period]: ../screenshots/em0_period.png "em0_avg_current_period"
[em0_avg_current_ledoff]: ../screenshots/em0_off.png "em0_avg_current_ledoff"
[em0_avg_current_ledon]: ../screenshots/em0_on.png "em0_avg_current_ledon"

[em1_avg_current_period]: ../screenshots/em1_period.png "em1_avg_current_period"
[em1_avg_current_ledoff]: ../screenshots/em1_off.png "em1_avg_current_ledoff"
[em1_avg_current_ledon]: ../screenshots/em1_on.png "em1_avg_current_ledon"

[em2_avg_current_period]: ../screenshots/em2_period.png "em2_avg_current_period"
[em2_avg_current_ledoff]: ../screenshots/em2_off.png "em2_avg_current_ledoff"
[em2_avg_current_ledon]: ../screenshots/em2_on.png "em2_avg_current_ledon"
[em2_led_period]: ../screenshots/em2_led_period.png "em2_led_period"
[em2_led_ledOnTime]: ../screenshots/em2_led_on.png "em2_led_ledOnTime"

[em3_avg_current_period]: ../screenshots/em3_period.png "em3_avg_current_period"
[em3_avg_current_ledoff]: ../screenshots/em3_off.png "em3_avg_current_ledoff"
[em3_avg_current_ledon]: ../screenshots/em3_on.png "em3_avg_current_ledon"
[em3_led_period]: ../screenshots/em3_led_period.png "em3_led_period"
[em3_led_ledOnTime]: ../screenshots/em3_led_on.png "em3_led_ledOnTime"
