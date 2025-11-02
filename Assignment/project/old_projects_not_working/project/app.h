/*****************************************************************************
 * @file
 * @brief Application interface provided to main().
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
 *
 * Editor: Feb 26, 2022, Dave Sluiter
 * Change: Added comment about use of .h files.
 *
 *
 *
 * Student edit:
 * @student Parth Thakkar, ParthRajeshkumar.Thakkar@coloardo.edu
 *
 *
 ******************************************************************************/

#ifndef APP_H
#define APP_H

#include "sl_power_manager.h"

#define EM3_MODE 3
#define EM1_MODE 1
// 0 = highest energy mode, 3 = lowest energy mode
//#define LOWEST_ENERGY_MODE 0
// #define LOWEST_ENERGY_MODE 1
 #define LOWEST_ENERGY_MODE 2
// #define LOWEST_ENERGY_MODE 3

// If PRINT_LOG_STATEMENTS is set to 1, PRINT_LOG macro will use LOG_INFO for logging.
#define PRINT_LOG_STATEMENTS 1

// If PRINT_LOG_STATEMENTS is set to 1, PRINT_LOG macro will use LOG_INFO for logging.
// Otherwise, PRINT_LOG is defined as an empty macro, effectively disabling logging.
#if (PRINT_LOG_STATEMENTS == 1)
#define PRINT_LOG LOG_INFO
#else
#define PRINT_LOG(...)
#endif

#define AUTHENTICATED_RFID {0x49, 0x04, 0xa4, 0x89}
#define AUTHENTICATED_ENCODER_VALUE 0x07


/****************************************************************************
 * Application Init.
 *****************************************************************************/
void app_init(void);

/****************************************************************************
 * Application Process Action.
 *****************************************************************************/
void app_process_action(void);

unsigned char * check_rfid_tag();

bool authenticate();

#endif // APP_H
