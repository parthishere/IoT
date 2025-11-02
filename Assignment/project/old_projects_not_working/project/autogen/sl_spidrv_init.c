#include "spidrv.h"
#include "sl_spidrv_instances.h"
#include "em_assert.h"


#include "sl_spidrv_SPIC_config.h"
#include "sl_spidrv_SPIDRV_RFID_config.h"

SPIDRV_HandleData_t sl_spidrv_SPIC_handle_data;
SPIDRV_Handle_t sl_spidrv_SPIC_handle = &sl_spidrv_SPIC_handle_data;

SPIDRV_HandleData_t sl_spidrv_SPIDRV_RFID_handle_data;
SPIDRV_Handle_t sl_spidrv_SPIDRV_RFID_handle = &sl_spidrv_SPIDRV_RFID_handle_data;

SPIDRV_Init_t sl_spidrv_init_SPIC = {
  .port = SL_SPIDRV_SPIC_PERIPHERAL,
#if defined(_USART_ROUTELOC0_MASK)
  .portLocationTx = SL_SPIDRV_SPIC_TX_LOC,
  .portLocationRx = SL_SPIDRV_SPIC_RX_LOC,
  .portLocationClk = SL_SPIDRV_SPIC_CLK_LOC,
#if defined(SL_SPIDRV_SPIC_CS_LOC)
  .portLocationCs = SL_SPIDRV_SPIC_CS_LOC,
#endif
#elif defined(_GPIO_USART_ROUTEEN_MASK)
  .portTx = SL_SPIDRV_SPIC_TX_PORT,
  .portRx = SL_SPIDRV_SPIC_RX_PORT,
  .portClk = SL_SPIDRV_SPIC_CLK_PORT,
#if defined(SL_SPIDRV_SPIC_CS_PORT)
  .portCs = SL_SPIDRV_SPIC_CS_PORT,
#endif
  .pinTx = SL_SPIDRV_SPIC_TX_PIN,
  .pinRx = SL_SPIDRV_SPIC_RX_PIN,
  .pinClk = SL_SPIDRV_SPIC_CLK_PIN,
#if defined(SL_SPIDRV_SPIC_CS_PIN)
  .pinCs = SL_SPIDRV_SPIC_CS_PIN,
#endif
#else
  .portLocation = SL_SPIDRV_SPIC_ROUTE_LOC,
#endif
  .bitRate = SL_SPIDRV_SPIC_BITRATE,
  .frameLength = SL_SPIDRV_SPIC_FRAME_LENGTH,
  .dummyTxValue = 0,
  .type = SL_SPIDRV_SPIC_TYPE,
  .bitOrder = SL_SPIDRV_SPIC_BIT_ORDER,
  .clockMode = SL_SPIDRV_SPIC_CLOCK_MODE,
  .csControl = SL_SPIDRV_SPIC_CS_CONTROL,
  .slaveStartMode = SL_SPIDRV_SPIC_SLAVE_START_MODE,
};

SPIDRV_Init_t sl_spidrv_init_SPIDRV_RFID = {
  .port = SL_SPIDRV_SPIDRV_RFID_PERIPHERAL,
#if defined(_USART_ROUTELOC0_MASK)
  .portLocationTx = SL_SPIDRV_SPIDRV_RFID_TX_LOC,
  .portLocationRx = SL_SPIDRV_SPIDRV_RFID_RX_LOC,
  .portLocationClk = SL_SPIDRV_SPIDRV_RFID_CLK_LOC,
#if defined(SL_SPIDRV_SPIDRV_RFID_CS_LOC)
  .portLocationCs = SL_SPIDRV_SPIDRV_RFID_CS_LOC,
#endif
#elif defined(_GPIO_USART_ROUTEEN_MASK)
  .portTx = SL_SPIDRV_SPIDRV_RFID_TX_PORT,
  .portRx = SL_SPIDRV_SPIDRV_RFID_RX_PORT,
  .portClk = SL_SPIDRV_SPIDRV_RFID_CLK_PORT,
#if defined(SL_SPIDRV_SPIDRV_RFID_CS_PORT)
  .portCs = SL_SPIDRV_SPIDRV_RFID_CS_PORT,
#endif
  .pinTx = SL_SPIDRV_SPIDRV_RFID_TX_PIN,
  .pinRx = SL_SPIDRV_SPIDRV_RFID_RX_PIN,
  .pinClk = SL_SPIDRV_SPIDRV_RFID_CLK_PIN,
#if defined(SL_SPIDRV_SPIDRV_RFID_CS_PIN)
  .pinCs = SL_SPIDRV_SPIDRV_RFID_CS_PIN,
#endif
#else
  .portLocation = SL_SPIDRV_SPIDRV_RFID_ROUTE_LOC,
#endif
  .bitRate = SL_SPIDRV_SPIDRV_RFID_BITRATE,
  .frameLength = SL_SPIDRV_SPIDRV_RFID_FRAME_LENGTH,
  .dummyTxValue = 0,
  .type = SL_SPIDRV_SPIDRV_RFID_TYPE,
  .bitOrder = SL_SPIDRV_SPIDRV_RFID_BIT_ORDER,
  .clockMode = SL_SPIDRV_SPIDRV_RFID_CLOCK_MODE,
  .csControl = SL_SPIDRV_SPIDRV_RFID_CS_CONTROL,
  .slaveStartMode = SL_SPIDRV_SPIDRV_RFID_SLAVE_START_MODE,
};

void sl_spidrv_init_instances(void) {
  SPIDRV_Init(sl_spidrv_SPIC_handle, &sl_spidrv_init_SPIC);
  SPIDRV_Init(sl_spidrv_SPIDRV_RFID_handle, &sl_spidrv_init_SPIDRV_RFID);
}
