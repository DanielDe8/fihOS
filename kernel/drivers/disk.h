#pragma once

#include "lib/types.h"

typedef struct {
    uint8_t drive;
    char model[41];
    uint32_t sectors;
} disk_t;

extern disk_t disks[4];
extern uint8_t disks_n;
extern uint16_t disk_buffer[256];
extern uint8_t* disk_buffer8;

uint8_t disk_read(uint8_t* buffer, uint8_t disk, uint32_t lba, uint8_t sector_count);
uint8_t disk_write(const uint8_t* buffer, uint8_t disk, uint32_t lba, uint8_t sector_count);
uint8_t disk_flush();
void disk_init();
void disk_list();