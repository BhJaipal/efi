CFLAGS  = -ffreestanding -fshort-wchar -mno-red-zone -mabi=ms -Wall -Wextra -Wno-write-strings -Wno-narrowing -Wno-missing-field-initializers
LDFLAGS = -nostdlib \
			--subsystem 10 \
			--entry efi_main \
			--pic-executable \
			--file-alignment 512 \
			--section-alignment 4096

ARCH = x86_64-w64-mingw32
CC = $(ARCH)-gcc
LD = $(ARCH)-ld

define SRC_to_OBJ
build/$(basename $(1)).o
endef

RED          := \033[31m
GREEN        := \033[32m
YELLOW       := \033[33m
BLUE         := \033[94m
PURPLE       := \033[95m
CYAN         := \033[96m
BOLD         := \033[1m
NC           := \033[0m

PRINT_STEP_DEL   = @printf "  $(RED)%-10s$(NC)  $(BOLD)%s$(NC)\n" "$(1)" "$(2)"
PRINT_STEP       = @printf "  $(YELLOW)%-10s$(NC)  $(BOLD)%s$(NC)\n" "$(1)" "$(2)"
PRINT_STEP_CC    = @printf "  $(BLUE)%-10s$(NC)  $(BOLD)%s$(NC)\n" "$(1)" "$(2)"
PRINT_STEP_MSDOS = @printf "  $(CYAN)%-10s$(NC)  $(BOLD)%s$(NC)\n" "$(1)" "$(2)"

SRC := $(wildcard src/*.cpp)
ELF_OBJ = $(foreach src, $(wildcard kernel/*.c), build/$(basename $(src)).o)
OBJ := $(foreach src, $(SRC), $(call SRC_to_OBJ,$(src)))

BIOS = -bios /usr/share/ovmf/OVMF.fd
QEMU = -no-reboot -m 256M -d int -D qemu.log

BOOT64    = BOOTX64.EFI
KERNEL    = kernel.elf

CONF_KERN = $(subst :,/,$(patsubst build/config/KERN=%,%,$(wildcard build/config/KERN=*)))
CONF_BOOT = $(subst :,/,$(patsubst build/config/BOOT=%,%,$(wildcard build/config/BOOT=*)))
CONF_IMG  =             $(patsubst build/config/IMG=%,%,$(wildcard build/config/IMG=*))

BOOT ?= $(CONF_BOOT)
KERN ?= $(CONF_KERN)
IMG  ?= $(CONF_IMG)

all: help

get_config:
	@echo KERN=$(CONF_KERN)
	@echo BOOt=$(CONF_BOOT)
	@echo IMG=$(CONF_IMG)

SHELL := /bin/bash
.ONESHELL:
set_config:
	@updated_k=
	@updated_b=
	@updated_i=
	@if [[ "$(BOOT)" != "$(CONF_BOOT)" ]]; then \
		updated_b=1;                            \
	fi
	
	@if [[ "$(KERN)" != "$(CONF_KERN)" ]]; then \
		updated_k=1;                            \
	fi
	
	@if [[ "$(IMG)"  != "$(CONF_IMG)"  ]]; then \
		updated_i=1;                            \
	fi
	
	@if ((  !updated_b && !updated_k && !updated_i )); then                             \
		echo "No update";                                                               \
	else                                                                                \
		if (( updated_k )); then                                                        \
			printf "KERN=\e[91m%-20s \e[0;1m ➜ \e[0;92m $(KERN)\e[0m\n" $(CONF_KERN);   \
			rm build/config/KERN*;                                                      \
			touch build/config/KERN=$(subst /,:,$(KERN));                               \
		fi;                                                                             \
		if (( updated_b )); then                                                        \
			printf "BOOT=\e[91m%-20s \e[0;1m ➜ \e[0;92m $(BOOT)\e[0m\n" $(CONF_BOOT);   \
			rm build/config/BOOT*;                                                      \
			touch build/config/BOOT=$(subst /,:,$(BOOT));                               \
		fi;                                                                             \
		if (( updated_i )); then                                                        \
			printf "IMG=\e[91m%-20s  \e[0;1m ➜ \e[0;92m $(IMG)\e[0m\n" $(CONF_IMG);     \
			rm build/config/IMG*;                                                       \
			touch build/config/IMG=$(IMG);                                              \
		fi;                                                                             \
	fi

init:
	mkdir -p build/config build/src build/kernel build/boot build/iso
	rm       build/config/*
	touch    build/config/KERN=build:vmkern.elf
	touch    build/config/BOOT=build:virt-addr.efi
	touch    build/config/IMG=msutil.img

build/%.o: %.cpp
	$(call PRINT_STEP_CC, "CC.EFI", $(<:.c=.o))
	@$(CC) -funsigned-char -Iinclude -Iinclude/kernel $(CFLAGS) -Wall -c $< -o $@

build/kernel/%.o: kernel/%.c
	$(call PRINT_STEP_CC, "CC.ELF", $(<:.c=.o))
	@gcc -funsigned-char $< -c -o $@ -ffreestanding -fno-pie -fno-stack-protector -Iinclude -Iinclude/kernel -mcmodel=kernel

build/%.efi: build/boot/%.o $(OBJ)
	$(call PRINT_STEP, "LD.EFI", $@)
	@$(LD) $(LDFLAGS) -o $@ $^
	@$(ARCH)-objcopy -R .comment -R .note -R .note.gnu.build-id $@

build/kernel.elf: $(ELF_OBJ)
	$(call PRINT_STEP, "LD.ELF", $@)
	@ld -T./kernel/kernel.ld --build-id -o $@ $^
	@strip $@

build/vmkern.elf: $(ELF_OBJ)
	$(call PRINT_STEP, "LD.WIN32", $@)
	@ld -T./kernel/vmkern.ld --build-id -o $@ $^
	@strip $@

build/uefi.img: $(CONF_BOOT) $(CONF_KERN)
	@printf "\e[1;32m CREATING DISK IMG\e[0m\n"
	@# 1. Create a 64MB empty file
	$(call PRINT_STEP_MSDOS, "DD", $@)
	@if [ -f $@ ]; then rm $@; fi
	@dd if=/dev/zero of=$@ bs=16M count=4 2> /dev/null
	
	@# 2. Create GPT partition table and a single EFI partition
	$(call PRINT_STEP_MSDOS, "PARTED", $@)
	@parted $@ -s mklabel gpt
	@parted $@ -s mkpart EFI fat32 2MiB 100%
	@parted $@ -s set 1 esp on
	
	$(call PRINT_STEP_MSDOS, "MSUTIL", $@)
	@mformat -i $@@@2M              -F -n "NEROS"
	@mmd     -i $@@@2M              ::/EFI
	@mmd     -i $@@@2M              ::/EFI/BOOT
	@mcopy   -i $@@@2M $(CONF_BOOT) ::/EFI/BOOT/$(BOOT64)
	@mcopy   -i $@@@2M $(CONF_KERN) ::/$(KERNEL)

.ONESHELL:
build/iso/mount.img: $(CONF_BOOT)  $(CONF_KERN)
	@rm build/iso/*.img
	$(call PRINT_STEP_MSDOS, "TRUNCATE", $@)
	@kernel_sz=$$(du -b $(CONF_KERN) | sed 's/\t[a-zA-Z\/\.\-]*//')
	@boot_sz=$$(du -b $(CONF_BOOT) | sed 's/\t[a-zA-Z\/\.\-]*//')
	@raw_sz=$$(($$kernel_sz + $$boot_sz + 65536))
	@aligned_sz=$$(( ($$raw_sz + 511) / 512 * 512 ))
	@truncate -s $$aligned_sz $@
	@sudo ./gen-img.sh $@ $(CONF_BOOT) $(CONF_KERN) $(KERNEL)
	
.ONESHELL:
build/iso/msutil.img: $(CONF_BOOT)  $(CONF_KERN)
	@rm build/iso/*.img
	$(call PRINT_STEP_MSDOS, "TRUNCATE", $@)
	@kernel_sz=$$(du -b $(CONF_KERN) | sed 's/\t[a-zA-Z\/\.\-]*//')
	@boot_sz=$$(du -b $(CONF_BOOT) | sed 's/\t[a-zA-Z\/\.\-]*//')
	@raw_sz=$$(($$kernel_sz + $$boot_sz + 65536))
	@aligned_sz=$$(( ($$raw_sz + 511) / 512 * 512 ))
	@truncate -s $$aligned_sz $@
	
	$(call PRINT_STEP_MSDOS, "MKVFAT", $@)
	@mkfs.vfat $@ -n "NEROS" > /dev/null
	@mmd   -i $@              ::/EFI
	@mmd   -i $@              ::/EFI/BOOT
	@mcopy -i $@ $(CONF_BOOT) ::/EFI/BOOT/$(BOOT64)
	@mcopy -i $@ $(CONF_KERN) ::/$(KERNEL)

build/uefi.iso: build/iso/$(CONF_IMG)
	@printf "   $(CYAN)%-10s$(NC)  $(BOLD)%s$(NC)\n" "XORRISO" "$@"
	@xorriso -as mkisofs        \
		-V "NEROS"              \
		-c boot.cat             \
		-e $(CONF_IMG)          \
		-no-emul-boot           \
		-isohybrid-gpt-basdat   \
		-o $@ build/iso/ 2> /dev/null

img: build/uefi.img
	@printf "  $(GREEN) QEMU $(NC)     $(BOLD)  $<$(NC)\n"
	@qemu-system-x86_64 $(BIOS) \
		-drive file=$<,format=raw \
		-net none \
		$(QEMU)
	@tail -n 35 qemu.log
	@printf "\n\r"

iso: build/uefi.iso
	@printf "  $(GREEN) QEMU $(NC)     $(BOLD)  $<$(NC)\n"
	@qemu-system-x86_64 $(BIOS) -cdrom $< -m 256M $(QEMU)
	@tail -n 35 qemu.log
	@printf "\n\r"

.ONESHELL:
clean:
	@for file in $(wildcard build/**/*.o) $(wildcard build/*.img); do
		printf "  $(RED)%-10s$(NC)  $(BOLD)%s$(NC)\n" "RM" "$$file"; \
		rm $$file; \
	done

docs:
	doxygen

define HELP
@printf "$(GREEN)%-20s $(YELLOW)%s$(NC)\n" $(1) $(2)
endef

help:
	$(call HELP, "help",	"Shows this help")
	$(call HELP, "init",	"Creates essential files and Run it 1st")
	$(call HELP, "clean",	"Removes all build files")
	$(call HELP, "img", 	"Run OS image")
	$(call HELP, "iso", 	"Run OS ISO")
	$(call HELP, "docs",	"Generate doxygen docs")
	$(call HELP, "build/iso/efi.img",	"Creates example OS ISO image sector")
	$(call HELP, "build/uefi.img",  	"Creates example OS image")
	$(call HELP, "build/uefi.iso",  	"Creates example OS ISO")
	$(call HELP, "get_config",			"Gets Current config")
	$(call HELP, "set_config",			"Change config with KERN=elf-kernel BOOT=efi-bootloader IMG=[msutil,mount].img multiple or one at a time")

