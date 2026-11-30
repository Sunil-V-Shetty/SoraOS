SHELL := /bin/sh

ifeq ($(shell uname -s),Darwin)
HOMEBREW_LLVM_CLANG := $(shell brew --prefix llvm 2>/dev/null)/bin/clang
ifneq ($(wildcard $(HOMEBREW_LLVM_CLANG)),)
CC := $(HOMEBREW_LLVM_CLANG)
else
CC := clang
endif
else
CC := clang
endif
TARGET := x86_64-unknown-none-elf
BUILD := build
LIMINE_DIR := $(BUILD)/limine
ISO_ROOT := $(BUILD)/iso
ISO := $(BUILD)/soraos.iso
KERNEL := $(BUILD)/kernel.elf
SOURCES := src/kernel/main.c src/arch/x86_64/serial.c src/arch/x86_64/keyboard.c src/drivers/framebuffer.c src/drivers/console.c src/shell/shell.c src/ui/boot_screen.c
HEADERS := include/limine.h include/soraos/boot_screen.h include/soraos/console.h include/soraos/framebuffer.h include/soraos/keyboard.h include/soraos/logo_asset.h include/soraos/serial.h include/soraos/shell.h
LOGO_OBJECT := $(BUILD)/logo_asset.o

# Limine v8.7.0 binary release, pinned to an immutable commit.
LIMINE_COMMIT := aad3edd370955449717a334f0289dee10e2c5f01
LIMINE_ARCHIVE := https://github.com/limine-bootloader/limine/archive/$(LIMINE_COMMIT).tar.gz

CFLAGS := --target=$(TARGET) -std=gnu11 -O2 -Wall -Wextra \
	-ffreestanding -fno-builtin -fno-stack-protector -fno-pic \
	-fno-asynchronous-unwind-tables -fno-unwind-tables \
	-m64 -march=x86-64 -mno-red-zone -mcmodel=kernel
LDFLAGS := --target=$(TARGET) -fuse-ld=lld -nostdlib -static \
	-Wl,--build-id=none -Wl,-z,max-page-size=0x1000 \
	-Wl,-T,linker.ld

.PHONY: all run clean limine

all: $(ISO)

$(BUILD):
	mkdir -p $@

$(LIMINE_DIR)/.ready: | $(BUILD)
	mkdir -p $(LIMINE_DIR)
	curl -fL $(LIMINE_ARCHIVE) | tar -xz --strip-components=1 -C $(LIMINE_DIR)
	$(MAKE) -C $(LIMINE_DIR)
	touch $@

limine: $(LIMINE_DIR)/.ready

$(LOGO_OBJECT): src/ui/logo_asset.S assets/soraos-logo.rgba | $(BUILD)
	$(CC) --target=$(TARGET) -c src/ui/logo_asset.S -o $@

$(KERNEL): $(SOURCES) $(HEADERS) $(LOGO_OBJECT) linker.ld Makefile | $(BUILD)
	$(CC) $(CFLAGS) -Iinclude $(LDFLAGS) -o $@ $(SOURCES) $(LOGO_OBJECT)

$(ISO): $(KERNEL) limine.conf $(LIMINE_DIR)/.ready
	mkdir -p $(ISO_ROOT)/boot/limine $(ISO_ROOT)/EFI/BOOT
	cp $(KERNEL) $(ISO_ROOT)/boot/kernel.elf
	cp limine.conf $(ISO_ROOT)/limine.conf
	cp limine.conf $(ISO_ROOT)/EFI/BOOT/limine.conf
	cp $(LIMINE_DIR)/limine-bios.sys $(ISO_ROOT)/boot/limine/
	cp $(LIMINE_DIR)/limine-bios-cd.bin $(ISO_ROOT)/boot/limine/
	cp $(LIMINE_DIR)/limine-uefi-cd.bin $(ISO_ROOT)/boot/limine/
	cp $(LIMINE_DIR)/BOOTX64.EFI $(ISO_ROOT)/EFI/BOOT/
	xorriso -as mkisofs -R -r -J -b boot/limine/limine-bios-cd.bin \
		-no-emul-boot -boot-load-size 4 -boot-info-table \
		--efi-boot boot/limine/limine-uefi-cd.bin --efi-boot-part \
		--efi-boot-image --protective-msdos-label $(ISO_ROOT) -o $(ISO)
	$(LIMINE_DIR)/limine bios-install $(ISO)

run: $(ISO)
	qemu-system-x86_64 -cdrom $(ISO) -m 512M -serial stdio -monitor none

clean:
	rm -rf $(BUILD)
