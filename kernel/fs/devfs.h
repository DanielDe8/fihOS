#pragma once

#include "fs/fs.h"

#define DEVFS_DEVICES_MAX 3

typedef struct {
    const char* path;
    ssize_t (*read)(void* buf, size_t size);
    ssize_t (*write)(const void* buf, size_t size);
} devfs_device_t;

extern const fs_api_t devfs_api;
extern fs_volume_t devfs_volume;
extern devfs_device_t devfs_devices[DEVFS_DEVICES_MAX];

uint8_t devfs_mount(fs_volume_t* volume, const char* mountpoint);
ssize_t devfs_open(fs_file_t* file, const char* path);
ssize_t devfs_close(fs_file_t* file);
ssize_t devfs_read(fs_file_t* file, void* buf, size_t size);
ssize_t devfs_write(fs_file_t* file, const void* buf, size_t size);
ssize_t devfs_null_read(void* buf, size_t size);
ssize_t devfs_zero_read(void* buf, size_t size);
ssize_t devfs_discard_write(const void* buf, size_t size);