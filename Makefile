OBJ_DIR = obj
BIN_DIR = bin
BOOT_DIR = boot
KERNEL_DIR = kernel

CC = gcc
LD = ld
AS = nasm

CFLAGS = -m32 -ffreestanding -fno-pie -I$(KERNEL_DIR)
LDFLAGS = -m elf_i386 -T linker.ld --oformat binary
ASFLAGS_BIN = -f bin
ASFLAGS_ELF = -f elf32
DRIVE ?= /dev/sdX

all: $(BIN_DIR)/image.bin
	@echo " OS Image successfully built!"
	@echo " Output: $(BIN_DIR)/image.bin"

$(BIN_DIR)/image.bin: $(BIN_DIR)/boot.bin $(BIN_DIR)/kernel.bin
	@mkdir -p $(BIN_DIR)
	cat $(BIN_DIR)/boot.bin $(BIN_DIR)/kernel.bin > $(BIN_DIR)/image.bin

$(BIN_DIR)/boot.bin: $(BOOT_DIR)/boot.asm
	@mkdir -p $(BIN_DIR)
	$(AS) $(ASFLAGS_BIN) $(BOOT_DIR)/boot.asm -o $(BIN_DIR)/boot.bin

$(OBJ_DIR)/load_kernel.o: $(BOOT_DIR)/load_kernel.asm
	@mkdir -p $(OBJ_DIR)
	$(AS) $(ASFLAGS_ELF) $(BOOT_DIR)/load_kernel.asm -o $(OBJ_DIR)/load_kernel.o

$(OBJ_DIR)/kernel.o: $(KERNEL_DIR)/kernel.c $(KERNEL_DIR)/common.h $(KERNEL_DIR)/font.h $(KERNEL_DIR)/life.h $(KERNEL_DIR)/prng.h
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $(KERNEL_DIR)/kernel.c -o $(OBJ_DIR)/kernel.o

$(BIN_DIR)/kernel.bin: $(OBJ_DIR)/load_kernel.o $(OBJ_DIR)/kernel.o $(OBJ_DIR)/life.o $(OBJ_DIR)/prng.o $(OBJ_DIR)/font.o linker.ld
	@mkdir -p $(BIN_DIR)
	$(LD) $(LDFLAGS) $(OBJ_DIR)/load_kernel.o $(OBJ_DIR)/kernel.o $(OBJ_DIR)/life.o $(OBJ_DIR)/prng.o $(OBJ_DIR)/font.o -o $(BIN_DIR)/kernel.bin
	truncate -s 10240 $(BIN_DIR)/kernel.bin

$(OBJ_DIR)/life.o: $(KERNEL_DIR)/life.c $(KERNEL_DIR)/life.h $(KERNEL_DIR)/common.h
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $(KERNEL_DIR)/life.c -o $(OBJ_DIR)/life.o

$(OBJ_DIR)/prng.o: $(KERNEL_DIR)/prng.c $(KERNEL_DIR)/prng.h
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $(KERNEL_DIR)/prng.c -o $(OBJ_DIR)/prng.o

$(OBJ_DIR)/font.o: $(KERNEL_DIR)/font.c $(KERNEL_DIR)/font.h $(KERNEL_DIR)/common.h
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $(KERNEL_DIR)/font.c -o $(OBJ_DIR)/font.o

.PHONY: clean
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: flash
flash: all
	@if [ "$$(id -u)" != "0" ]; then \
		echo "Error: 'make flash' needs root privileges. Run with sudo."; \
		exit 1; \
	fi
	@if [ "$(DRIVE)" = "/dev/sdX" ]; then \
		echo "Error: no DRIVE specified. Run with DRIVE=/dev/sdX (e.g. sudo make flash DRIVE=/dev/sdb)."; \
		exit 1; \
	fi
	@echo " Flashing to $(DRIVE)..."
	dd if=$(BIN_DIR)/image.bin of=$(DRIVE) bs=512 status=progress
	sync