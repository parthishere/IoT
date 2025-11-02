/***************************************************************************
 * @file
 * @brief Core application logic.
 *******************************************************************************
 * # License
 * <b>Copyright 2020 Silicon Laboratories Inc. www.silabs.com</b>
 *******************************************************************************
 *
 * SPDX-License-Identifier: Zlib
 *
 * The licensor of this software is Silicon Laboratories Inc.
 *
 * This software is provided 'as-is', without any express or implied
 * warranty. In no event will the authors be held liable for any damages
 * arising from the use of this software.
 *
 * Permission is granted to anyone to use this software for any purpose,
 * including commercial applications, and to alter it and redistribute it
 * freely, subject to the following restrictions:
 *
 * 1. The origin of this software must not be misrepresented; you must not
 *    claim that you wrote the original software. If you use this software
 *    in a product, an acknowledgment in the product documentation would be
 *    appreciated but is not required.
 * 2. Altered source versions must be plainly marked as such, and must not be
 *    misrepresented as being the original software.
 * 3. This notice may not be removed or altered from any source distribution.
 *
 * Date:        02-25-2022
 * Author:      Dave Sluiter
 * Description: This code was created by the Silicon Labs application wizard
 *              and started as "Bluetooth - SoC Empty".
 *              It is to be used only for ECEN 5823 "IoT Embedded Firmware".
 *              The MSLA referenced above is in effect.
 *
 *
 *
 * Student edit: parth Thakkar
 * @student     ParthRajeshkumar.Thakkar@colorado.edu
 *
 *
 *
 ******************************************************************************/
#include "em_common.h"
#include "app_assert.h"
#include "sl_bluetooth.h"
#include "gatt_db.h"
#include "app.h"
#include "src/ble.h"

// *************************************************
// Students: It is OK to modify this file.
//           Make edits appropriate for each
//           assignment.
// *************************************************

#include "sl_status.h" // for sl_status_print()

#include "src/ble_device_type.h"
#include "src/gpio.h"
#include "src/lcd.h"

// Assignment 2 related import
#include "src/oscillators.h"
#include "src/irq.h"
#include "src/timers.h"
#include "src/MFRC522.h"

// Include logging specifically for this .c file
#define INCLUDE_LOG_DEBUG 1
#include "src/log.h"

// *************************************************
// Power Manager
// *************************************************

// See: https://docs.silabs.com/gecko-platform/latest/service/power_manager/overview
#if defined(SL_CATALOG_POWER_MANAGER_PRESENT)

// -----------------------------------------------------------------------------
// defines for power manager callbacks
// -----------------------------------------------------------------------------
// Return values for app_is_ok_to_sleep():
//   Return false to keep sl_power_manager_sleep() from sleeping the MCU.
//   Return true to allow system to sleep when you expect/want an IRQ to wake
//   up the MCU from the call to sl_power_manager_sleep() in the main while (1)
//   loop.
//
#if (LOWEST_ENERGY_MODE == 0) // check if lowest energy mode is EM0
#define APP_IS_OK_TO_SLEEP (false)
#else
#define APP_IS_OK_TO_SLEEP (true)
#endif

// Return values for app_sleep_on_isr_exit():
//   SL_POWER_MANAGER_IGNORE; // The module did not trigger an ISR and it doesn't want to contribute to the decision
//   SL_POWER_MANAGER_SLEEP;  // The module was the one that caused the system wakeup and the system SHOULD go back to sleep
//   SL_POWER_MANAGER_WAKEUP; // The module was the one that caused the system wakeup and the system MUST NOT go back to sleep
//
// Notes:
//       SL_POWER_MANAGER_IGNORE, we see calls to app_process_action() on each IRQ. This is the
//       expected "normal" behavior.
//
//       SL_POWER_MANAGER_SLEEP, the function app_process_action()
//       in the main while(1) loop will not be called! It would seem that sl_power_manager_sleep()
//       does not return in this case.
//
//       SL_POWER_MANAGER_WAKEUP, doesn't seem to allow ISRs to run. Main while loop is
//       running continuously, flooding the VCOM port with printf text with LETIMER0 IRQs
//       disabled somehow, LED0 is not flashing.

#define APP_SLEEP_ON_ISR_EXIT (SL_POWER_MANAGER_IGNORE)
// #define APP_SLEEP_ON_ISR_EXIT   (SL_POWER_MANAGER_SLEEP)
// #define APP_SLEEP_ON_ISR_EXIT   (SL_POWER_MANAGER_WAKEUP)

#endif // defined(SL_CATALOG_POWER_MANAGER_PRESENT)

unsigned char status, cardstr[MAX_LEN + 1];
uint16_t result = 0;
unsigned char UID[5];
// a private key to scramble data writing/reading to/from RFID card:
unsigned char Mx1[7][5] = {{0x12, 0x45, 0xF2, 0xA8}, {0xB2, 0x6C, 0x39, 0x83}, {0x55, 0xE5, 0xDA, 0x18}, {0x1F, 0x09, 0xCA, 0x75}, {0x99, 0xA2, 0x50, 0xEC}, {0x2C, 0x88, 0x7F, 0x3D}};
unsigned char SectorKey[7];
uint8_t card_data[17];

uint8_t value = 0;
char str1[17] = {'\0'};
char str2[17] = {'\0'};
char str3[17] = {'\0'};
char str4[17] = {'\0'};
char tmp_str[65] = {'\0'};

// *************************************************
// Power Manager Callbacks
// The values returned by these 2 functions AND
// adding and removing power manage requirements is
// how we control when EM mode the MCU goes to when
// sl_power_manager_sleep() is called in the main
// while (1) loop.
// *************************************************

#if defined(SL_CATALOG_POWER_MANAGER_PRESENT)

bool app_is_ok_to_sleep(void)
{
  return APP_IS_OK_TO_SLEEP;
} // app_is_ok_to_sleep()

sl_power_manager_on_isr_exit_t app_sleep_on_isr_exit(void)
{
  return APP_SLEEP_ON_ISR_EXIT;
} // app_sleep_on_isr_exit()

#endif // defined(SL_CATALOG_POWER_MANAGER_PRESENT)

/**
 * @brief Application initialization function.
 * This function is responsible for setting up the application. It includes initializing
 * log systems, configuring power management settings, initializing peripherals like
 * oscillators, timers, GPIOs, and I2C modules as per the application's requirements.
 */
SL_WEAK void app_init(void)
{

  // Check if the lowest energy mode is 0 or 3 then we don't have to change the manager requirement
  if (LOWEST_ENERGY_MODE != 0 && LOWEST_ENERGY_MODE != EM3_MODE)
  {
    // Setting the lowest_energy_mode that board can go
    sl_power_manager_add_em_requirement(LOWEST_ENERGY_MODE);
  }

  // Initializing Oscillator for LETIMER module
  init_Oscillator();

  // Initializing LETIMER0
  init_Timer();

  // Initializing GPIOs
  gpioInit();

  MFRC522_Init();
  timerWaitUs_polled(1000000);

  status = Read_MFRC522(VersionReg);
  LOG_INFO("Running RC522");
  LOG_INFO("ver:%x", status);

  turnOffRFID();
  sensor_Disable();

} // app_init()

/**
 * @brief Application process action function.
 * This function is designed to process actions based on events. It continuously checks
 * for new events and acts accordingly, such as reading data from the SI7021 sensor upon
 * a LETIMER0 underflow event.
 */
SL_WEAK void app_process_action(void)
{

} // app_process_action()

unsigned char * check_rfid_tag()
{
  MFRC522_Init();
  for (int i = 0; i < 16; i++)
  {
    cardstr[i] = 0;
  }
  status = 0;
  // Find cards
  status = MFRC522_Request(PICC_REQIDL, cardstr);
  if (status == MI_OK)
  {
    result = 0;
    result++;
    LOG_INFO("Card:%x,%x,%x", cardstr[0], cardstr[1], cardstr[2]);
    //
    // Anti-collision, return card serial number == 4 bytes
    // timerWaitUs_polled(1000);
    status = MFRC522_Anticoll(cardstr);
    if (status == MI_OK)
    {
      result++;
      LOG_INFO("UID:%x %x %x %x", cardstr[0], cardstr[1], cardstr[2], cardstr[3]);
      UID[0] = cardstr[0];
      UID[1] = cardstr[1];
      UID[2] = cardstr[2];
      UID[3] = cardstr[3];
      UID[4] = cardstr[4];
     
    }
  }
  else
  {
    LOG_INFO("Waiting for Card, status 0x%X", status);
  }


  MFRC522_StopCrypto1();
  MFRC522_Halt();
  turnOffRFID();
  return cardstr;
}


bool authenticate(){
  return true;
}

/**************************************************************************
 * Bluetooth stack event handler.
 * This overrides the dummy weak implementation.
 *
 * @param[in] evt Event coming from the Bluetooth stack.
 *
 * The code here will process events from the Bluetooth stack. This is the only
 * opportunity we will get to act on an event.
 *
 *****************************************************************************/
void sl_bt_on_event(sl_bt_msg_t *evt)
{

  // Just a trick to hide a compiler warning about unused input parameter evt.
  (void)evt;
  // check_rfid_tag();
   handle_ble_event(evt); // bluetooth event actions

#if (DEVICE_IS_BLE_SERVER == 1)
  // state_machine_si7021(evt); //  pass event to state machine
#else
  discovery_State_Machine(evt); // Event to discovery state machine for client implementation
#endif

} // sl_bt_on_event()
