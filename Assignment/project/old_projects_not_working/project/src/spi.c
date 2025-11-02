#include "spi.h"

// Include logging specifically for this .c file
#define INCLUDE_LOG_DEBUG 1
#include "src/log.h"

SPIDRV_HandleData_t handleData;
SPIDRV_Handle_t handle = &handleData;
static bool RFID_transfer_complete = false;

void TransferComplete(SPIDRV_Handle_t handle, Ecode_t transferStatus, int itemsTransferred)
{
  (void)handle;
    if (transferStatus == ECODE_EMDRV_SPIDRV_OK)
    {
        RFID_transfer_complete = true;
    }
    else{
        LOG_ERROR("SPI RFID error, code : %d %d\n\r", transferStatus, itemsTransferred);
    }
}

void transmitBytes(uint8_t *t_data, int size_in_bytes)
{
    selectRFID();
    RFID_transfer_complete = false;
    SPIDRV_MTransmit(sl_spidrv_SPIDRV_RFID_handle, t_data, size_in_bytes, TransferComplete);
    while (!RFID_transfer_complete)
        ;
    deselectRFID();
}

void receiveBytes(uint8_t *r_data, int size_in_bytes)
{
    selectRFID();
    RFID_transfer_complete = false;
    SPIDRV_MReceive(sl_spidrv_SPIDRV_RFID_handle, r_data, size_in_bytes, TransferComplete);
    while (!RFID_transfer_complete)
        ;
    deselectRFID();
}
