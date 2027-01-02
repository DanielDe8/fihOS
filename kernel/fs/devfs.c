#include "devfs.h"

#include <types.h>
#include <string.h>
#include <stdio.h>
#include "drivers/tty.h"
#include "fs/fs.h"

const fs_api_t devfs_api = (fs_api_t) {
    .open = &devfs_open,
    .close = &devfs_close,
    .read = &devfs_read,
    .write = &devfs_write,
};
fs_volume_t devfs_volume = (fs_volume_t) {
    .present = 1,
    .label = "devfs",
    .api = &devfs_api,
};
devfs_device_t devfs_devices[DEVFS_DEVICES_MAX] = {
    (devfs_device_t) { "tty", tty_read, tty_write },
    (devfs_device_t) { "null", devfs_null_read, devfs_discard_write },
    (devfs_device_t) { "zero", devfs_zero_read, devfs_discard_write },
};

uint8_t devfs_mount(fs_volume_t* volume, const char* mountpoint) {
    *volume = devfs_volume;
    volume->mountpoint = mountpoint;
    printf("[DEVFS] devfs mounted at (%s)!\n", mountpoint);
    return 0;
}

ssize_t devfs_open(fs_file_t* file, const char* path) {
    for (uint8_t i = 0; i < DEVFS_DEVICES_MAX; i++) {
        devfs_device_t* device = &devfs_devices[i];

        if (!device->path) continue; // skip empty devices

        if (strcmp(path, device->path) == 0) {
            file->api_data = device;
            file->path = device->path;
            file->path_len = strlen(device->path);
            return 0;
        }
    }

    return -1;
}

ssize_t devfs_close(fs_file_t* file) {
    (void) file;

    printf("[DEVFS] nuh uh\n");
    return 0;
}

ssize_t devfs_read(fs_file_t* file, void* buf, size_t size) {
    devfs_device_t* device = file->api_data;

    if (!device || !device->read) return -10;

    return device->read(buf, size);
}

ssize_t devfs_write(fs_file_t* file, const void* buf, size_t size) {
    devfs_device_t* device = file->api_data;

    if (!device || !device->write) return -10;

    return device->write(buf, size);
}

ssize_t devfs_null_read(void* buf, size_t size) {
    (void) buf;
    (void) size;

    return 0; // 0 as in 0 bytes read
}

ssize_t devfs_zero_read(void* buf, size_t size) {
    memset(buf, 0, size); // fill buffer with zeroes

    return size;
}

ssize_t devfs_discard_write(const void* buf, size_t size) {
    (void) buf;

    return size;
}