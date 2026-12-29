#include "disk.h"

#include "lib/types.h"
#include "lib/stdio.h"
#include "drivers/ata_pio.h"

disk_t disks[4];
uint8_t disks_n;
uint16_t disk_buffer[256];
uint8_t* disk_buffer8 = (uint8_t*) &disk_buffer;

uint8_t disk_read(uint8_t* buffer, uint8_t disk, uint32_t lba, uint8_t sector_count) {
    return ata_pio_read((uint16_t*) buffer, lba, sector_count, disks[disk].drive);
}

uint8_t disk_write(const uint8_t* buffer, uint8_t disk, uint32_t lba, uint8_t sector_count) {
    return ata_pio_write((uint16_t*) buffer, lba, sector_count, disks[disk].drive);
}

uint8_t disk_flush() {
    return ata_pio_flush();
}

void disk_init() {
    for (uint8_t drive_i = 0; drive_i < 2; drive_i++) {
        uint8_t status = ata_pio_id(disk_buffer, drive_i);

        printf("[DISK] (Drive %d) ", drive_i);

        if (status == 0) {
            disks[disks_n].drive = drive_i;

            for (uint8_t model_i = 0; model_i < 20; model_i++) { // 40 characters = 20 words
                uint16_t model_word = disk_buffer[27 + model_i]; // fist word of model = 27th word of the result

                disks[disks_n].model[(model_i * 2)] = (model_word & 0xff00) >> 8; // characters are swapped
                disks[disks_n].model[(model_i * 2) + 1] = model_word & 0xff;
            }

            for (uint8_t model_i = 40; model_i > 0; model_i--) {
                if (disks[disks_n].model[model_i] != ' ' && model_i != 40) { 
                    disks[disks_n].model[model_i + 1] = 0; // null terminate to cut trailing spaces
                    break;
                }
            }

            disks[disks_n].sectors = ((uint32_t*) disk_buffer)[30]; // 60th and 61st 16-bit word

            printf("%s - %d sectors", disks[disks_n].model, disks[disks_n].sectors);

            disks_n++;
        } else {
            if (status == 5) puts("NONE");
            else printf("ERROR %d", status);
        }

        puts("\n");
    }
}

void disk_list() {
    for (uint8_t i = 0; i < disks_n; i++) {
        printf("[DISK %d - drive %d] %s - %d sectors\n", i, disks[i].drive, disks[i].model, disks[i].sectors);
    }
}