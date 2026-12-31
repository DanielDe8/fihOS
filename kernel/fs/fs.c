#include "fs.h"

#include "lib/types.h"
#include "lib/string.h"
#include "drivers/disk.h"
#include "fs/fat16.h"
#include "fs/devfs.h"

fs_volume_t fs_volumes[FS_MAX_VOLUMES];
fs_file_t fs_files[FS_MAX_FILES];

void fs_init() {
    devfs_mount(&fs_volumes[0], "/dev/");

    for (uint8_t i = 0; i < disks_n; i++) { // TODO: actual volumes
        ssize_t volume_i = fs_volume_slot();
        if (volume_i < 0) break;

        fat16_mount(&fs_volumes[volume_i], "/", i);
    }

    fs_open("/dev/tty"); // fd 0 - stdin
    fs_open("/dev/tty"); // fd 1 - stdout
    fs_open("/dev/tty"); // fd 2 - stderr
}

ssize_t fs_open(const char* path) {
    ssize_t fd = fs_file_slot();
    if (fd == -1) return -2;

    fs_file_t* file = &fs_files[fd];

    for (size_t i = 0; i < FS_MAX_VOLUMES; i++) {
        fs_volume_t* volume = &fs_volumes[i];

        if (!volume->present) continue; // skip empty slots

        size_t mountpoint_len = strlen(volume->mountpoint);
        if (strncmp(path, volume->mountpoint, mountpoint_len) == 0) { // path starts with volumes mountpoint
            *file = (fs_file_t) {
                .volume = volume
            };

            ssize_t err = volume->api->open(file, &path[mountpoint_len]); // skip mountpoint path (/dev/x -> x)
            if (err) return err;

            file->present = 1;

            return fd;
        }
    }
    return -1;
}

ssize_t fs_close(ssize_t fd) {
    if (fd < 0 || fd >= FS_MAX_FILES) return -2;

    fs_file_t* file = &fs_files[fd];
    if (!file->present) return -1;

    if (file->volume->api->close) { // only call api close if present
        ssize_t err = file->volume->api->close(file);
        if (err) return err;
    }

    *file = (fs_file_t) { 0 }; // clear file even if api.close not called
    return 0;
}

ssize_t fs_read(ssize_t fd, void* buf, size_t size) {
    if (fd < 0 || fd >= FS_MAX_FILES) return -2;

    fs_file_t* file = &fs_files[fd];
    if (!file->present) return -1;
    if (!file->volume->api->read) return -3;

    return file->volume->api->read(file, buf, size);
}

ssize_t fs_write(ssize_t fd, const void* buf, size_t size) {
    if (fd < 0 || fd >= FS_MAX_FILES) return -2;

    fs_file_t* file = &fs_files[fd];
    if (!file->present) return -1;
    if (!file->volume->api->write) return -3;

    return file->volume->api->write(file, buf, size);
}

ssize_t fs_file_slot() {
    for (size_t i = 0; i < FS_MAX_FILES; i++) {
        if (!fs_files[i].present) return i;
    }
    return -1;
}

ssize_t fs_volume_slot() {
    for (size_t i = 0; i < FS_MAX_VOLUMES; i++) {
        if (!fs_volumes[i].present) return i;
    }
    return -1;
}