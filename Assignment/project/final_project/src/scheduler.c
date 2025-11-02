/*******************************************************************************
 * Copyright (C) 2023 by Parth Thakkar
 *
 * Redistribution, modification or use of this software in source or binary
 * forms is permitted as long as the files maintain this copyright. Users are
 * permitted to modify this and use it to learn about the field of embedded
 * software. Parth Thakkar and the University of Colorado are not liable for
 * any misuse of this material.
 * ****************************************************************************/

/**
 * @file    schedular.c
 * @brief   Implementation of a simple event-driven scheduler for embedded systems.
 *          This scheduler manages events related to LETIMER0 underflow, LETIMER0 COMP1,
 *          and I2C communication. It provides functions to set these events and retrieve
 *          the next event to be processed, ensuring thread-safe operations.
 *
 *          Sends event signal to bluetooth event callback function
 *
 * @author  Parth Thakkar
 * @date    15th Feb 2024
 */

#include "scheduler.h" // Include the scheduler's header file

// Include logging specifically for this .c file
#define INCLUDE_LOG_DEBUG 1
#include "src/log.h"

#define NOT_SET 0 // Define a constant for unset events


static discovery_state_t current_discovery_state = stateInitialState;

/**
 * @brief Sets the LETIMER0 underflow event in the scheduler.
 *
 * This function marks the LETIMER0 underflow event as pending in the scheduler's event structure.
 * It uses critical sections to ensure that the operation is atomic and safe from concurrent access issues.
 * Sends Signal to Bluetooth stack call back function with external signal
 */
void schedulerSetEventUF()
{
  CORE_DECLARE_IRQ_STATE;
  // enter critical section
  CORE_ENTER_CRITICAL(); // Enter a critical section to prevent interruption during flag handling.

  // Send external Event Signal to state machine
  sl_bt_external_signal(evtLETIMER0_UF);

  // exit critical section
  CORE_EXIT_CRITICAL(); // Exit the critical section, allowing other interrupts to be processed.
} // schedulerSetEventXXX()


/**
 * @brief Sets the LETIMER0 COMP1 event in the scheduler.
 *
 * Marks the LETIMER0 compare match 1 event as pending, using critical sections to protect the operation.
 * Sends Signal to Bluetooth stack call back function with external signal
 */
void schedularSetEventCOMP1()
{
  CORE_DECLARE_IRQ_STATE;
  // enter critical section
  CORE_ENTER_CRITICAL(); // Enter a critical section to prevent interruption during flag handling.

  // Send external Event Signal to state machine
  sl_bt_external_signal(evtLETIMER0_COMP1);

  // exit critical section
  CORE_EXIT_CRITICAL(); // Exit the critical section, allowing other interrupts to be processed.
}

/**
 * Sends an external event signal corresponding to button 0 (PB0) to the state machine.
 * This function is designed to be called within an interrupt service routine or another part
 * of the application where button 0's press event needs to be communicated to the system's
 * state machine for handling. It enters a critical section to ensure the atomicity of the
 * operation, preventing any concurrent access or interruption that could potentially lead to
 * race conditions or incorrect system behavior.
 */
void schedularSetEventPB0()
{
  CORE_DECLARE_IRQ_STATE;
  // enter critical section
  CORE_ENTER_CRITICAL(); // Enter a critical section to prevent interruption during flag handling.

  // Send external Event Signal to state machine
  sl_bt_external_signal(evtBTN0);

  // exit critical section
  CORE_EXIT_CRITICAL(); // Exit the critical section, allowing other interrupts to be processed.
}

/**
 * Sends an external event signal corresponding to button 1 (PB1) to the state machine.
 * Similar to `schedularSetEventPB0`, this function communicates a button 1 press event to
 * the system's state machine. It securely manages the operation within a critical section
 * to ensure that the signal sending is atomic, preventing disruptions that could affect the
 * system's response to the event. This mechanism is crucial in real-time and interrupt-driven
 * systems to maintain correct operation and state transitions.
 */
void schedularSetEventPB1()
{
  CORE_DECLARE_IRQ_STATE;
  // enter critical section
  CORE_ENTER_CRITICAL(); // Enter a critical section to prevent interruption during flag handling.

  // Send external Event Signal to state machine
  sl_bt_external_signal(evtBTN1);

  // exit critical section
  CORE_EXIT_CRITICAL(); // Exit the critical section, allowing other interrupts to be processed.
}



void schedularSetEventEncoder()
{
  CORE_DECLARE_IRQ_STATE;
  // enter critical section
  CORE_ENTER_CRITICAL(); // Enter a critical section to prevent interruption during flag handling.

  // Send external Event Signal to state machine
  sl_bt_external_signal(evtEncoder);

  // exit critical section
  CORE_EXIT_CRITICAL(); // Exit the critical section, allowing other interrupts to be processed.
}


/**
 * @brief Manages the discovery process state machine for BLE services and characteristics.
 *
 * This function progresses through a series of states to discover BLE services and
 * characteristics, and to enable indications for discovered characteristics. The state
 * machine starts in the initial state and moves through discovering services,
 * discovering characteristics, enabling indications, and ends when the process is complete.
 * The transition between states is triggered by BLE events indicating the completion of each
 * discovery step or a change in connection status.
 *
 * @param bt_event Pointer to the BLE event structure received from the BLE stack.
 *                 This structure contains the event information that determines state transitions.
 */
void discovery_State_Machine(sl_bt_msg_t *bt_event)
{
  // Retrieve pointer to the global BLE data structure
  ble_data_struct_t *ble_data_ptr = getBleDataPtr();

  // Status code variable for storing the result of Silicon Labs API function calls
  sl_status_t sc;

  // Switch statement to handle different states of the discovery process
  switch (current_discovery_state)
  {
  // Initial state: Awaiting a connection to be opened
  case stateInitialState:
    // Check if the received event is a connection opened event
    if (SL_BT_MSG_ID(bt_event->header) == sl_bt_evt_connection_opened_id)
    {
      // Transition to the service discovery state
      current_discovery_state = stateDiscoveringHTMService;
      PRINT_LOG("Finding Services : from state machine\n\r");

      uint8_t thermometer_service_uuid[2] = OTS_SERVICE_UUID;

      // Initiate discovery of primary services based on uuid on the connected device
      sc = sl_bt_gatt_discover_primary_services_by_uuid(ble_data_ptr->appConnectionHandle,
                                                        sizeof(thermometer_service_uuid),
                                                        thermometer_service_uuid);

      // Error handling if the discovery could not be started
      if (sc != SL_STATUS_OK)
      {
        LOG_ERROR("htm sl_bt_gatt_discover_primary_services_by_uuid() returned != 0 status=0x%04x", (unsigned int)sc);
      }
    }
    break;

  // State for discovering services
  case stateDiscoveringHTMService:
    // Check if the discovery process is completed
    if (SL_BT_MSG_ID(bt_event->header) == sl_bt_evt_gatt_procedure_completed_id)
    {
      // Transition to the characteristic discovery state
      current_discovery_state = stateDiscoveringButtonService;
      PRINT_LOG("Finding HTM service : from state machine\n\r");

      // Define the UUID for the button service to discover
      uint8_t button_service_uuid[16] = BUTTON_SERVICE_UUID;

      // Initiate discovery of service by UUID
      sc = sl_bt_gatt_discover_primary_services_by_uuid(ble_data_ptr->appConnectionHandle,
                                                        sizeof(button_service_uuid),
                                                        button_service_uuid);

      // Error handling if the characteristic discovery could not be started
      if (sc != SL_STATUS_OK)
      {
        LOG_ERROR("button sl_bt_gatt_discover_primary_services_by_uuid() returned != 0 status=0x%04x", (unsigned int)sc);
      }
    }
    break;

  // State for discovering services
  case stateDiscoveringButtonService:
    // Check if the discovery process is completed
    if (SL_BT_MSG_ID(bt_event->header) == sl_bt_evt_gatt_procedure_completed_id)
    {
      // Transition to the characteristic discovery state
      current_discovery_state = stateDiscoveringHTMCharacteristic;
      PRINT_LOG("Finding HTM characteristic : from state machine\n\r");

      // Define the UUID for the thermometer characteristic to discover
      uint8_t thermometer_characteristic_uuid[2] = OTS_CHARACTERISTIC_UUID;

      // Initiate discovery of characteristics by UUID
      sc = sl_bt_gatt_discover_characteristics_by_uuid(
          bt_event->data.evt_gatt_procedure_completed.connection,
          ble_data_ptr->rfidHandle,
          sizeof(thermometer_characteristic_uuid),
          (const uint8_t *)thermometer_characteristic_uuid);

      // Error handling if the characteristic discovery could not be started
      if (sc != SL_STATUS_OK)
      {
        LOG_ERROR("HTM sl_bt_gatt_discover_characteristics_by_uuid() returned != 0 status=0x%04x", (unsigned int)sc);
      }
    }
    break;

  // State for discovering characteristics
  case stateDiscoveringHTMCharacteristic:
    // Check if the characteristic discovery process is completed
    if (SL_BT_MSG_ID(bt_event->header) == sl_bt_evt_gatt_procedure_completed_id)
    {
      // Transition to the indication enabling state
      current_discovery_state = stateDiscoveringButtonCharacteristic;
      PRINT_LOG("Finding Button characteristic : from state machine\n\r");

      // Define the UUID for the thermometer characteristic to discover
      uint8_t button_characteristic_uuid[16] = BUTTON_CHARACTERISTIC_UUID;

      // Initiate discovery of characteristics by UUID
      sc = sl_bt_gatt_discover_characteristics_by_uuid(
          bt_event->data.evt_gatt_procedure_completed.connection,
          ble_data_ptr->rotaryEncoderServiceHandle,
          sizeof(button_characteristic_uuid),
          (const uint8_t *)button_characteristic_uuid);

      // Error handling if enabling indications failed
      if (sc != SL_STATUS_OK)
      {
        // SL_STATUS_IN_PROGRESS ((sl_status_t)0x0005): Operation is in progress and not yet complete (pass or fail).
        LOG_ERROR("button sl_bt_gatt_discover_characteristics_by_uuid() returned != 0 status=0x%04x", (unsigned int)sc);
      }
    }
    break;

  // State for discovering characteristics
  case stateDiscoveringButtonCharacteristic:
    // Check if the characteristic discovery process is completed
    if (SL_BT_MSG_ID(bt_event->header) == sl_bt_evt_gatt_procedure_completed_id)
    {
      /// Transition to the final state of the discovery process
      
      current_discovery_state = stateEnablingHTMIndication;
      

      sc = sl_bt_gatt_set_characteristic_notification(
          bt_event->data.evt_gatt_procedure_completed.connection,
          ble_data_ptr->rfidDataCharacteristicHandle,
          sl_bt_gatt_indication);

      // Error handling if enabling indications failed
      if (sc != SL_STATUS_OK)
      {
        // SL_STATUS_IN_PROGRESS ((sl_status_t)0x0005): Operation is in progress and not yet complete (pass or fail).
        LOG_ERROR("HTM sl_bt_gatt_set_characteristic_notification() returned != 0 status=0x%04x", (unsigned int)sc);
      }
    }
    break;

  // State for enabling indications
  case stateEnablingHTMIndication:
    // Check if the indication enabling process is completed
    if (SL_BT_MSG_ID(bt_event->header) == sl_bt_evt_gatt_procedure_completed_id)
    {

      // Transition to the final state of the discovery process
      PRINT_LOG("HTM Indication Enabled : from state machine\n\r");
      current_discovery_state = stateEnablingBTNIndication;
      ble_data_ptr->ok_to_send_ots_indications = true;
      
      sc = sl_bt_gatt_set_characteristic_notification(
          bt_event->data.evt_gatt_procedure_completed.connection,
          ble_data_ptr->rotaryEncoderCharacteristicHandle,
          sl_bt_gatt_indication);

      // Error handling if enabling indications failed
      if (sc != SL_STATUS_OK)
      {
        // SL_STATUS_IN_PROGRESS ((sl_status_t)0x0005): Operation is in progress and not yet complete (pass or fail).
        LOG_ERROR("BTN sl_bt_gatt_set_characteristic_notification() returned != 0 status=0x%04x", (unsigned int)sc);
      }

      
    }
    break;

  // State for enabling indications
  case stateEnablingBTNIndication:
    // Check if the indication enabling process is completed
    if (SL_BT_MSG_ID(bt_event->header) == sl_bt_evt_gatt_procedure_completed_id)
    {
      PRINT_LOG("BTN Indication Enabled : from state machine\n\r");
      ble_data_ptr->ok_to_send_encoder_indications = true;
      displayPrintf(DISPLAY_ROW_CONNECTION, "Handling Indications");
      current_discovery_state = stateEndState;
    }

    break;

  // Final state: Awaiting connection closure to reset to the initial state
  case stateEndState:
    // Check if the connection has been closed
    if (SL_BT_MSG_ID(bt_event->header) == sl_bt_evt_connection_closed_id)
    {
      PRINT_LOG("End State : from state machine\n\r");
      // Reset to the initial state to be ready for a new discovery process
      current_discovery_state = stateInitialState;
    }
    break;
  }
}
