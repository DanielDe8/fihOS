#include "fat16.h"

#include "lib/types.h"
#include "lib/string.h"
#include "lib/stdio.h"
#include "drivers/disk.h"
#include "fs/fs.h"

const fs_api_t fat16_api = (fs_api_t) {
    .open = &fat16_open,
};

fat16_volume_t fat16_volumes[FS_MAX_VOLUMES];

uint8_t fat16_mount(fs_volume_t* volume, const char* mountpoint, uint8_t disk) {
    fat16_volume_t* fat_volume = &fat16_volumes[disk];

    uint8_t err = disk_read(disk_buffer8, disk, 0, 1); // read boot sector
    if (err) return 2 + err; // at least 3

    if (disk_buffer[255] != 0xaa55) return 2; // invalid boot signature

    uint16_t sectors_n16 = *((uint16_t*) &disk_buffer8[19]);
    uint32_t sectors_n32 = *((uint32_t*) &disk_buffer8[32]);

    *fat_volume = (fat16_volume_t) {
        // set present after validation
        .disk = disk,
        .bytes_per_sec = *((uint16_t*) &disk_buffer8[11]),
        .sec_per_clust = disk_buffer8[13],
        .res_sec = *((uint16_t*) &disk_buffer8[14]),
        .fats_n = disk_buffer8[16],
        .root_slots = *((uint16_t*) &disk_buffer8[17]),
        .sectors_n = sectors_n16 != 0 ? sectors_n16 : sectors_n32, // use 32-bit sector count if 16-bit one == 0
        .fat_size = *((uint16_t*) &disk_buffer8[22])
    };

    if (fat_volume->bytes_per_sec != 512 || fat_volume->sec_per_clust == 0) return 1; // invalid disk

    memcpy(fat_volume->oem, &disk_buffer8[3], 8);
    fat_volume->oem[8] = 0;
    memcpy(fat_volume->label, &disk_buffer8[43], 11);
    fat_volume->label[11] = 0;

    strtrimend(fat_volume->oem, ' ');
    strtrimend(fat_volume->label, ' ');

    fat_volume->present = 1;

    *volume = (fs_volume_t) {
        .present = 1,
        .label = fat_volume->label,
        .mountpoint = mountpoint,
        .size_sec = fat_volume->sectors_n,
        .api = &fat16_api,
        .api_data = fat_volume
    };

    printf("[FAT16] Disk %d (%s) mounted at (%s)!\n", disk, fat_volume->label, mountpoint);
    return 0;
}

ssize_t fat16_open(fs_file_t* file, const char* path) {
    printf("[FAT16_OPEN] WIP opening %s\n", path);
    return -1;
}