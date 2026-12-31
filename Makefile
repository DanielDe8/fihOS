.PHONY: all build run run_bin clean install run_device
.DEFAULT_GOAL = build

NAME := fihos

OUT_DIR := ./out
KERNEL_DIR := kernel
KERNEL_OUT_DIR := $(OUT_DIR)/$(KERNEL_DIR)
BOOT_DIR := boot
BOOT_OUT_DIR := $(OUT_DIR)/$(BOOT_DIR)
IMG_DIR := ./img

KERNEL_INCLUDE_DIR := $(KERNEL_DIR)
KERNEL_C_SOURCES := $(shell find $(KERNEL_DIR) -type f -name "*.c")
KERNEL_ASM_SOURCES := $(shell find $(KERNEL_DIR) -type f -name "*.asm")
KERNEL_HEADERS := $(shell find $(KERNEL_DIR) -type f -name "*.h")
KERNEL_OBJS := $(patsubst $(KERNEL_DIR)/%.c, $(KERNEL_OUT_DIR)/%.o, $(KERNEL_C_SOURCES)) \
			   $(patsubst $(KERNEL_DIR)/%.asm, $(KERNEL_OUT_DIR)/%.o, $(KERNEL_ASM_SOURCES))

KERNEL_CFLAGS := -ffreestanding -m32 -mgeneral-regs-only -I$(KERNEL_INCLUDE_DIR) -Wall -Wextra

CROSS_COMPILE := i386-elf-
CC := $(CROSS_COMPILE)gcc
LD := $(CROSS_COMPILE)ld
AR := $(CROSS_COMPILE)ar
ASM := nasm
QEMU := qemu-system-i386

IMG := $(IMG_DIR)/$(NAME).img
IMG2 := disk2.img

KERNEL_ADDRESS := 0x10000

$(BOOT_OUT_DIR)/%.bin: $(BOOT_DIR)/%.asm $(BOOT_OUT_DIR)/kernel_sectors.asm $(BOOT_DIR)/*.asm
	@mkdir -p $(dir $@)
	$(ASM) $< -f bin -o $@

# bytes / 512 -> sectors; + 511 to ceil
$(BOOT_OUT_DIR)/kernel_sectors.asm: $(KERNEL_OUT_DIR)/kernel.bin
	@mkdir -p $(dir $@)
	@sectors=$$(( ($$(wc -c < $<) + 511) / 512 )); \
	echo "KERNEL SECTORS: $$sectors"; \
	echo "KERNEL_SECTORS equ $$sectors" > $@

$(KERNEL_OUT_DIR)/%.o: */%.asm $(KERNEL_HEADERS)
	@mkdir -p $(dir $@)
	$(ASM) $< -f elf -o $@

$(KERNEL_OUT_DIR)/%.o: */%.c $(KERNEL_HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(KERNEL_CFLAGS) -c $< -o $@

$(KERNEL_OUT_DIR)/kernel.bin: $(KERNEL_OUT_DIR)/kernel_entry.o $(KERNEL_OBJS)
	@mkdir -p $(dir $@)
	$(LD) -o $@ -Ttext $(KERNEL_ADDRESS) $^ --oformat binary -e kernel_entry

$(OUT_DIR)/image.bin: $(BOOT_OUT_DIR)/boot.bin $(KERNEL_OUT_DIR)/kernel.bin
	@mkdir -p $(dir $@)
	cat $^ > $@

$(IMG): $(OUT_DIR)/image.bin
	@mkdir -p $(dir $@)
	dd if=/dev/zero of=$@ bs=512 count=2880
	dd if=$< of=$@ bs=512 conv=notrunc

$(IMG2):
	@mkdir -p $(dir $@)
	mkfs.fat -C -F 16 -S 512 -s 4 -n DISK2 $@ 16384

all: clean build
build: $(IMG)

run: $(IMG) $(IMG2)
	$(QEMU) -drive file=$(IMG),format=raw,if=ide,index=0 \
			-drive file=$(IMG2),format=raw,if=ide,index=1 #-d in_asm,cpu

run_bin: $(OUT_DIR)/image.bin
	$(QEMU) -hda $<

clean:
	@rm -rf $(OUT_DIR) $(IMG_DIR) $(IMG2)

install: build
	sudo dd if=out/image.bin of=$(DEVICE) bs=512 conv=notrunc,sync

run_device: build
	sudo $(QEMU) -drive file=$(DEVICE),format=raw,if=ide,index=0

