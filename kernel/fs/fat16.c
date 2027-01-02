#include "fat16.h"

#include <types.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "drivers/disk.h"
#include "fs/fs.h"

const fs_api_t fat16_api = (fs_api_t) {
    .open = &fat16_open,
    .close = &fat16_close,
    .read = &fat16_read,
};

fat16_volume_t fat16_volumes[FS_MAX_VOLUMES];
fat16_entry_t fat16_entries[FS_MAX_FILES];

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
        .root_entries = *((uint16_t*) &disk_buffer8[17]),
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

    fat_volume->root_start = fat_volume->res_sec + (fat_volume->fat_size * fat_volume->fats_n);
    fat_volume->root_sectors = ((fat_volume->root_entries * 32) + 511) / 512; // + 511 to ceil
    fat_volume->data_start = fat_volume->root_start + fat_volume->root_sectors;
    fat_volume->data_clusters = (fat_volume->sectors_n - fat_volume->data_start) / fat_volume->sec_per_clust;

    if (fat_volume->data_clusters < 4085 || fat_volume->data_clusters > 65524) return 1; // not fat16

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
    fat16_volume_t* fat_volume = file->volume->api_data;

    char path_8_3[12];
    int8_t err = fat16_path_8_3(path_8_3, path);
    if (err) return -2;

    for (size_t sector_i = 0; sector_i < fat_volume->root_sectors; sector_i++) { // sectors in root
        uint8_t err = disk_read(disk_buffer8, fat_volume->disk, fat_volume->root_start + sector_i, 1);
        if (err) return -err - 2;

        for (uint8_t entry_i = 0; entry_i < 512 / 32; entry_i++) { // entries in sector
            fat16_entry_t* entry = (fat16_entry_t*) &disk_buffer8[entry_i * 32];

            if ((uint8_t) entry->filename[0] == 0xe5) continue; // deleted
            else if (entry->filename[0] == 0x00) return -1; // end

            if (
                FAT_ATTR_LFN(entry->attr) ||
                FAT_ATTR_DIR(entry->attr) ||
                FAT_ATTR_VOLUME_ID(entry->attr)
            ) continue;

            if (memcmp(path_8_3, entry->filename, 11) == 0) { // match!
                ssize_t entry_slot = fat16_entry_slot();
                if (entry_slot == -1) return -1;

                fat16_entry_t* entries_entry = &fat16_entries[entry_slot];
                *entries_entry = *entry;

                file->api_data = entries_entry;
                file->size = entry->size;

                printf("[FAT OPEN] (%s) is (%d) B, starts at (%d)", path, file->size, entry->cluster_low);

                return 0;
            }
        }
    }

    return -1;
}

ssize_t fat16_close(fs_file_t* file) {
    *((fat16_entry_t*) file->api_data) = (fat16_entry_t) { 0 }; // clear entry = free the slot
    return 0;
}

ssize_t fat16_read(fs_file_t* file, void* buf, size_t size) {
    fat16_volume_t* fat_volume = file->volume->api_data;
    fat16_entry_t* fat_entry = file->api_data;
    uint8_t* buf8 = (uint8_t*) buf;
    uint8_t err;

    size_t bytes_read = 0;
    size_t offset_bytes = file->offset % 512;
    uint16_t offset_sectors = (file->offset / 512) % fat_volume->sec_per_clust;
    uint16_t offset_clusters = file->offset / (fat_volume->sec_per_clust * 512);

    uint16_t cluster = fat_entry->cluster_low;

    if (file->offset > file->size) return 0;
    size = MIN(size, file->size - file->offset); // dont read past eof

    while (bytes_read < size && cluster < 0xfff8) {
        if (offset_clusters == 0) {
            for (uint8_t sec_i = offset_sectors; sec_i < fat_volume->sec_per_clust; sec_i++) {
                offset_sectors = 0; // offset sectors only the first cluster

                size_t read_bytes = MIN(512 - offset_bytes, size - bytes_read);
                if (read_bytes == 0) break;

                err = disk_read(
                    disk_buffer8, fat_volume->disk, 
                    fat_volume->data_start + ((cluster - 2) * fat_volume->sec_per_clust) + sec_i,
                    1
                );
                if (err) return -err - 2;

                memcpy(&buf8[bytes_read], &disk_buffer8[offset_bytes], read_bytes);
                offset_bytes = 0; // offset bytes only on the first sector

                bytes_read += read_bytes; // bytes_read in past tense
            }

            if (bytes_read >= size) break;
        } else offset_clusters--;
        
        err = disk_read(disk_buffer8, fat_volume->disk, fat_volume->res_sec + ((cluster * 2) / 512), 1); // read fat
        if (err) return -err - 2;

        cluster = disk_buffer[cluster % 256];
    }

    file->offset += bytes_read;
    return bytes_read;
}

ssize_t fat16_entry_slot() {
    for (size_t i = 0; i < FS_MAX_FILES; i++) {
        if (!fat16_entries[i].filename[0]) return i; // if first char is space
    }
    return -1;
}

int8_t fat16_path_8_3(char* path_8_3, const char* path) {
    memset(path_8_3, ' ', 11);
    path_8_3[11] = 0;

    const char* path_period = strchr(path, '.');
    size_t path_period_pos = path_period ? path_period - path : 0; // bc path_period can be null

    if (path_period) {
        strncpy(path_8_3, path, MIN(path_period_pos, 8));
        strncpy(&path_8_3[8], &path[path_period_pos + 1], 3);

        if (path_period_pos > 8) return -2; // filename too long
        if (strlen(&path[path_period_pos + 1]) > 3) return -2;
    } else {
        if (strlen(path) > 8) return -2; // same here
        strncpy(path_8_3, path, 8);
    }
    strupr(path_8_3);

    return 0;
}