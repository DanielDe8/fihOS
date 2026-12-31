#pragma once

#include "lib/types.h"
#include "fs/fs.h"

typedef struct {
    bool_t present;
    uint8_t disk;
    char oem[9]; // 8 chars + \0
    uint16_t bytes_per_sec; // bytes per sector
    uint8_t sec_per_clust; // sectors per cluster
    uint16_t res_sec; // reserved sectors including the boot sector
    uint8_t fats_n;
    uint16_t root_slots;
    uint32_t sectors_n;
    uint16_t fat_size;
    char label[12]; // 11 chars + \0
} fat16_volume_t;

extern const fs_api_t fat16_api;
extern fat16_volume_t fat16_volumes[FS_MAX_VOLUMES];

uint8_t fat16_mount(fs_volume_t* volume, const char* mountpoint, uint8_t disk);
ssize_t fat16_open(fs_file_t* file, const char* path);