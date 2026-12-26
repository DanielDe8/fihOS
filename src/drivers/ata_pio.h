#pragma once

#include "lib/types.h"

#define ATA_DATA_PORT       0x1F0
#define ATA_ERROR_PORT      0x1F1
#define ATA_SEC_COUNT_PORT  0x1F2
#define ATA_LBA_LOW_PORT    0x1F3
#define ATA_LBA_MID_PORT    0x1F4
#define ATA_LBA_HIGH_PORT   0x1F5
#define ATA_DRIVE_HEAD_PORT 0x1F6
#define ATA_CMD_PORT        0x1F7
#define ATA_STATUS_PORT     0x1F7
#define ATA_ALT_STATUS_PORT 0x3F6
#define ATA_DEV_CTRL_PORT   0x3F6

#define ATA_READ_CMD  0x20
#define ATA_WRITE_CMD 0x30
#define ATA_FLUSH_CMD 0xE7
#define ATA_ID_CMD    0xEC

#define ATA_STATUS_BUSY(stat) (((stat) & 0b10000000) != 0)
#define ATA_STATUS_DRDY(stat) (((stat) & 0b01000000) != 0)
#define ATA_STATUS_DF(stat)   (((stat) & 0b00100000) != 0)
#define ATA_STATUS_DRQ(stat)  (((stat) & 0b00001000) != 0)
#define ATA_STATUS_ERR(stat)  (((stat) & 0b00000001) != 0)

uint8_t ata_pio_read(uint16_t* buffer, uint32_t lba, uint8_t sector_count, uint8_t drive);
uint8_t ata_pio_write(const uint16_t* buffer, uint32_t lba, uint8_t sector_count, uint8_t drive);
uint8_t ata_pio_flush();
uint8_t ata_pio_id(uint16_t* buffer, uint8_t drive);