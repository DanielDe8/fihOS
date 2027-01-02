#pragma once

#include <types.h>
#include "fs/fs.h"

#define FAT_ATTR_READ_ONLY(attr) ((attr & 0b00000001) != 0)
#define FAT_ATTR_HIDDEN(attr)    ((attr & 0b00000010) != 0)
#define FAT_ATTR_SYSTEM(attr)    ((attr & 0b00000100) != 0)
#define FAT_ATTR_VOLUME_ID(attr) ((attr & 0b00001000) != 0)
#define FAT_ATTR_DIR(attr)       ((attr & 0b00010000) != 0)
#define FAT_ATTR_ARCHIVE(attr)   ((attr & 0b00100000) != 0)
#define FAT_ATTR_LFN(attr)       ((attr & 0b00001111) == 0x0f)

typedef struct {
    bool_t present;
    uint8_t disk;
    char oem[9]; // 8 chars + \0
    uint16_t bytes_per_sec; // bytes per sector
    uint8_t sec_per_clust; // sectors per cluster
    uint16_t res_sec; // reserved sectors including the boot sector
    uint8_t fats_n;
    uint16_t root_entries;
    uint32_t sectors_n;
    uint16_t fat_size;
    char label[12]; // 11 chars + \0

    uint32_t root_start;
    uint32_t root_sectors;
    uint32_t data_start;
    uint32_t data_clusters;
} fat16_volume_t;

typedef struct {
    char filename[8];
    char filename_ext[3];
    uint8_t attr;
    uint8_t case_flags;
    uint8_t created_csec;
    uint16_t created_time;
    uint16_t created_date;
    uint16_t accessed_date;
    uint16_t cluster_high; // always 0 for fat16
    uint16_t modified_time;
    uint16_t modified_date;
    uint16_t cluster_low;
    uint32_t size;
} __attribute__ ((packed)) fat16_entry_t;

typedef struct {
    // TODO
} __attribute__ ((packed)) fat16_entry_lfn_t;

extern const fs_api_t fat16_api;
extern fat16_volume_t fat16_volumes[FS_MAX_VOLUMES];

uint8_t fat16_mount(fs_volume_t* volume, const char* mountpoint, uint8_t disk);
ssize_t fat16_open(fs_file_t* file, const char* path);
ssize_t fat16_close(fs_file_t* file);
ssize_t fat16_read(fs_file_t* file, void* buf, size_t size);
ssize_t fat16_entry_slot();
int8_t fat16_path_8_3(char* path_8_3, const char* path);