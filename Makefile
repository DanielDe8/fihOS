.PHONY: all build run run_bin clean install run_device
.DEFAULT_GOAL = build

NAME := fihos

SRC_DIR := ./src
OUT_DIR := ./out
IMG_DIR := ./img
BOOT_DIR := ./boot
INCLUDE_DIR := $(SRC_DIR)
C_SOURCES := $(shell find $(SRC_DIR) -type f -name "*.c")
ASM_SOURCES := $(shell find $(SRC_DIR) -type f -name "*.asm")
HEADERS := $(shell find $(SRC_DIR) -type f -name "*.h")
OBJ_FILES := $(patsubst $(SRC_DIR)/%.c, $(OUT_DIR)/%.o, $(C_SOURCES)) \
			 $(patsubst $(SRC_DIR)/%.asm, $(OUT_DIR)/%.o, $(ASM_SOURCES))

CC := i386-elf-gcc
CFLAGS := -ffreestanding -m32 -mgeneral-regs-only -I$(INCLUDE_DIR) -Wall -Wextra
LD := i386-elf-ld
ASM := nasm
QEMU := qemu-system-i386

IMG := $(IMG_DIR)/$(NAME).img
IMG2 := disk2.img

KERNEL_ADDRESS := 0x10000

$(OUT_DIR)/%.bin: $(BOOT_DIR)/%.asm $(BOOT_DIR)/kernel_sectors.asm $(BOOT_DIR)/*.asm
	@mkdir -p $(dir $@)
	$(ASM) $< -f bin -o $@

# bytes / 512 -> sectors; + 511 to ceil
$(BOOT_DIR)/kernel_sectors.asm: $(OUT_DIR)/kernel.bin
	@sectors=$$(( ($$(wc -c < $<) + 511) / 512 )); \
	echo "KERNEL SECTORS: $$sectors"; \
	echo "KERNEL_SECTORS equ $$sectors" > $@

$(OUT_DIR)/%.o: */%.asm $(HEADERS)
	@mkdir -p $(dir $@)
	$(ASM) $< -f elf -o $@

$(OUT_DIR)/%.o: */%.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_DIR)/kernel.bin: $(OUT_DIR)/kernel_entry.o $(OBJ_FILES)
	@mkdir -p $(dir $@)
	$(LD) -o $@ -Ttext $(KERNEL_ADDRESS) $^ --oformat binary -e kernel_entry

$(OUT_DIR)/image.bin: $(OUT_DIR)/boot.bin $(OUT_DIR)/kernel.bin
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
	@rm -rf $(OUT_DIR) $(IMG_DIR) $(BOOT_DIR)/kernel_sectors.asm $(IMG2)

install: build
	sudo dd if=out/image.bin of=$(DEVICE) bs=512 conv=notrunc,sync

run_device: build
	sudo $(QEMU) -drive file=$(DEVICE),format=raw,if=ide,index=0

