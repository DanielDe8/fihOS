.PHONY: build img run run_bin clean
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

IMG := $(IMG_DIR)/$(NAME).iso

$(OUT_DIR)/%.bin: */%.asm
	@mkdir -p $(dir $@)
	$(ASM) $< -f bin -o $@

$(OUT_DIR)/%.o: */%.asm $(HEADERS)
	@mkdir -p $(dir $@)
	$(ASM) $< -f elf -o $@

$(OUT_DIR)/%.o: */%.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_DIR)/kernel.bin: $(OUT_DIR)/kernel_entry.o $(OBJ_FILES)
	@mkdir -p $(dir $@)
	$(LD) -o $@ -Ttext 0x1000 $^ --oformat binary -e kmain

$(OUT_DIR)/image.bin: $(OUT_DIR)/boot.bin $(OUT_DIR)/kernel.bin $(OUT_DIR)/zeroes.bin
	@mkdir -p $(dir $@)
	cat $^ > $@

$(IMG): $(OUT_DIR)/image.bin
	@mkdir -p $(dir $@)
	dd if=/dev/zero of=$@ bs=512 count=2880
	dd if=$< of=$@ bs=512 conv=notrunc

all: clean build
build: $(IMG)

run: build
	$(QEMU) -drive file=$(IMG) #-d in_asm,cpu

run_bin: $(OUT_DIR)/image.bin
	$(QEMU) -hda $<

clean:
	@rm -rf $(OUT_DIR) $(IMG_DIR)

install: build
	sudo dd if=out/image.bin of=$(DEVICE) bs=512 conv=notrunc

run_device: build
	sudo $(QEMU) -drive file=$(DEVICE),format=raw,if=ide,index=0

