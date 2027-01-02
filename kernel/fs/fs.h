#pragma once

#include <types.h>

#define FS_MAX_VOLUMES 8
#define FS_MAX_FILES 256
// #define FS_MAX_MOUNTPOINT_LEN 64

typedef struct fs_api fs_api_t; // because vol_t -> api_t -> file_t -> vol_t and so on

typedef struct {
    bool_t present;
    const char* label;
    const char* mountpoint;
    size_t size_sec;
    const fs_api_t* api;
    void* api_data;
} fs_volume_t;

typedef struct {
    bool_t present;
    const char* path;
    uint16_t path_len;
    uint8_t flags;
    size_t size;
    size_t offset;
    fs_volume_t* volume;
    void* api_data;
} fs_file_t;

struct fs_api {
    ssize_t (*open)(fs_file_t* file, const char* path);
    ssize_t (*close)(fs_file_t* file);
    ssize_t (*read)(fs_file_t* file, void* buf, size_t size);
    ssize_t (*write)(fs_file_t* file, const void* buf, size_t size);
};

extern fs_volume_t fs_volumes[FS_MAX_VOLUMES];
extern fs_file_t fs_files[FS_MAX_FILES];

void fs_init();
ssize_t fs_open(const char* path);
ssize_t fs_close(ssize_t fd);
ssize_t fs_read(ssize_t fd, void* buf, size_t size);
ssize_t fs_write(ssize_t fd, const void* buf, size_t size);
ssize_t fs_file_slot();
ssize_t fs_volume_slot();