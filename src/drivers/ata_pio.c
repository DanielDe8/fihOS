#include "ata_pio.h"

#include "cpu/io.h"

void ata_pio_wait_400ns() {
    inb(ATA_ALT_STATUS_PORT);
    inb(ATA_ALT_STATUS_PORT);
    inb(ATA_ALT_STATUS_PORT);
    inb(ATA_ALT_STATUS_PORT);
}

uint8_t ata_pio_wait_busy() { // wait until BSY clears
    uint8_t status;
    do {
        status = inb(ATA_STATUS_PORT);
    } while (ATA_STATUS_BUSY(status));

    if (ATA_STATUS_ERR(status)) return 1; // errors mean nothig when BSY is set -> check after BSY clears
    else if (ATA_STATUS_DF(status)) return 2;

    return 0;
}

uint8_t ata_pio_wait_drq() { // wait until DRQ is set
    uint8_t status;
    do {
        status = inb(ATA_STATUS_PORT);

        if (ATA_STATUS_ERR(status)) return 1; // if error DRQ may never set -> must check inside loop
        else if (ATA_STATUS_DF(status)) return 2;
    } while (!ATA_STATUS_DRQ(status));

    return 0;
}

uint8_t ata_pio_wait_busy_drq() {
    uint8_t err = ata_pio_wait_busy();
    return (err == 0) ? ata_pio_wait_drq() : err; // wait for DRQ only when no error, otherwise return old error
}

void ata_pio_begin(uint32_t lba, uint8_t sector_count, uint8_t drive) {
    outb(ATA_DRIVE_HEAD_PORT, ((lba >> 24) & 0xf) | (drive << 4) | 0b11100000); // https://wiki.osdev.org/ATA_PIO_Mode#Drive_/_Head_Register_(I/O_base_+_6)
    outb(ATA_SEC_COUNT_PORT, sector_count);
    outb(ATA_LBA_LOW_PORT, lba & 0x0000ff);
    outb(ATA_LBA_MID_PORT, (lba & 0x00ff00) >> 8);
    outb(ATA_LBA_HIGH_PORT, (lba & 0xff0000) >> 16);
}

uint8_t ata_pio_read(uint16_t* buffer, uint32_t lba, uint8_t sector_count, uint8_t drive) {
    uint8_t err;

    ata_pio_begin(lba, sector_count, drive);
    outb(ATA_CMD_PORT, ATA_READ_CMD);

    uint16_t sector_count_loop = sector_count != 0 ? sector_count : 256; // sector_count = 0 -> 256 sectors
    for (uint16_t s = 0; s < sector_count_loop; s++) {
        ata_pio_wait_400ns();

        err = ata_pio_wait_busy_drq();
        if (err) return err;

        for (uint16_t w = 0; w < 256; w++) { // 256 words per sector
            *buffer++ = inw(ATA_DATA_PORT);
        }
    }

    return 0;
}

uint8_t ata_pio_write(const uint16_t* buffer, uint32_t lba, uint8_t sector_count, uint8_t drive) {
    uint8_t err;

    ata_pio_begin(lba, sector_count, drive);
    outb(ATA_CMD_PORT, ATA_WRITE_CMD);

    uint16_t sector_count_loop = sector_count != 0 ? sector_count : 256; // sector_count = 0 -> 256 sectors
    for (uint16_t s = 0; s < sector_count_loop; s++) {
        ata_pio_wait_400ns();

        err = ata_pio_wait_busy_drq();
        if (err) return err;

        for (uint16_t w = 0; w < 256; w++) { // 256 words per sector
            outw(ATA_DATA_PORT, *buffer++);
        }
        ata_pio_wait_400ns();

        err = ata_pio_wait_busy();
        if (err) return err;
    }

    return ata_pio_flush(); // no steps after -> can just return the return code of flush
}

uint8_t ata_pio_flush() {
    outb(ATA_CMD_PORT, ATA_FLUSH_CMD);
    ata_pio_wait_400ns();

    return ata_pio_wait_busy();
}

uint8_t ata_pio_id(uint16_t* buffer, uint8_t drive) {
    uint8_t err;

    ata_pio_begin(0, 0, drive); // clear lba and sector count for the signature
    outb(ATA_CMD_PORT, ATA_ID_CMD);
    ata_pio_wait_400ns();

    if (inb(ATA_STATUS_PORT) == 0) return 5; // missing drive

    err = ata_pio_wait_busy();
    if (err) return err;

    uint8_t status;
    do {
        status = inb(ATA_STATUS_PORT);

        if (ATA_STATUS_ERR(status)) return 1;
        else if (ATA_STATUS_DF(status)) return 2;
        else if (inb(ATA_LBA_MID_PORT) != 0 || inb(ATA_LBA_HIGH_PORT) != 0) return 4; // not ATA -> may never set DRQ
    } while (!ATA_STATUS_DRQ(status));

    for (uint16_t w = 0; w < 256; w++) { // 256 words per sector
        *buffer++ = inw(ATA_DATA_PORT);
    }

    return 0;
}