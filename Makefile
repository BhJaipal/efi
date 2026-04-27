CFLAGS  = -ffreestanding -fshort-wchar -mno-red-zone -mabi=ms -Wall -Wextra
LDFLAGS = -nostdlib \
    		-Wl,-subsystem,10 \
    		-Wl,-entry,efi_main \
			-Wl,--pic-executable \
    		-Wl,--file-alignment,512 \
    		-Wl,--section-alignment,4096

ARCH = x86_64-w64-mingw32
CC = $(ARCH)-gcc-win32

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

PRINT_STEP_DEL   = @printf "  $(RED)%-7s$(NC)  $(BOLD)%s$(NC)\n" "$(1)" "$(2)"
PRINT_STEP       = @printf "  $(YELLOW)%-7s$(NC)  $(BOLD)%s$(NC)\n" "$(1)" "$(2)"
PRINT_STEP_CC    = @printf "  $(BLUE)%-7s$(NC)  $(BOLD)%s$(NC)\n" "$(1)" "$(2)"
PRINT_STEP_MSDOS = @printf "  $(CYAN)%-7s$(NC)  $(BOLD)%s$(NC)\n" "$(1)" "$(2)"

SRC := $(wildcard src/*.c)
ELF_OBJ = $(foreach src, $(wildcard kernel/*.c), build/$(basename $(src)).o)
OBJ := $(foreach src, $(SRC), $(call SRC_to_OBJ,$(src)))

BIOS = -bios /usr/share/ovmf/OVMF.fd
QEMU = -no-reboot -m 256M -d int -D qemu.log

MAIN      = boot/classic.c

BOOT64    = BOOTX64.EFI
KERNEL    = kernel.elf

CONF_KERN = $(subst :,/,$(patsubst build/config/KERN=%,%,$(wildcard build/config/KERN=*)))
CONF_BOOT = $(subst :,/,$(patsubst build/config/BOOT=%,%,$(wildcard build/config/BOOT=*)))

BOOT ?= $(CONF_BOOT)
KERN ?= $(CONF_KERN)

all: help

get_config:
	@echo $(subst :,/,$(patsubst build/config/%,%,$(wildcard build/config/KERN=*)))
	@echo $(subst :,/,$(patsubst build/config/%,%,$(wildcard build/config/BOOT=*)))

SHELL := /bin/bash
.ONESHELL:
set_config:
	@updated_k=
	@updated_b=
	@if [[ "$(BOOT)" != "$(CONF_BOOT)" ]]; then \
		updated_b=1;                            \
	fi
	
	@if [[ "$(KERN)" != "$(CONF_KERN)" ]]; then \
		updated_k=1;                            \
	fi
	
	@if ((  updated_b && updated_k )); then                                         \
		printf "BOOT=\e[91m%-20s \e[0;1m ➜ \e[0;92m $(BOOT)\e[0m\n" $(CONF_BOOT);   \
		printf "KERN=\e[91m%-20s \e[0;1m ➜ \e[0;92m $(KERN)\e[0m\n" $(CONF_KERN);   \
		rm build/config/*;                                                          \
		touch build/config/BOOT=$(subst /,:,$(BOOT));                               \
		touch build/config/KERN=$(subst /,:,$(KERN));                               \
	elif (( updated_k )); then                                                      \
		printf "KERN=\e[91m%-20s \e[0;1m ➜ \e[0;92m $(KERN)\e[0m\n" $(CONF_KERN);   \
		rm build/config/KERN*;                                                      \
		touch build/config/KERN=$(subst /,:,$(KERN));                               \
	elif (( updated_b )); then                                                      \
		printf "BOOT=\e[91m%-20s \e[0;1m ➜ \e[0;92m $(BOOT)\e[0m\n" $(CONF_BOOT);   \
		rm build/config/BOOT*;                                                      \
		touch build/config/BOOT=$(subst /,:,$(BOOT));                               \
	else                                                                            \
		echo "No update";                                                           \
	fi

init:
	mkdir -p build/config build/src build/kernel build/boot build/iso
	touch build/config/KERN=build:kernel.elf
	touch build/config/BOOT=build:classic.efi

build/%.o: %.S
	$(call PRINT_STEP_CC, "CC", $(<:.S=.o))
	@$(CC) -Iinclude $(CFLAGS) -Wall -c $< -o $@

build/%.o: %.c
	$(call PRINT_STEP_CC, "CC", $(<:.c=.o))
	@$(CC) -Iinclude $(CFLAGS) -Wall -c $< -o $@

build/kernel/%.o: kernel/%.c
	$(call PRINT_STEP_CC, "CC", $(<:.c=.o))
	@gcc $< -c -o $@ -ffreestanding -fno-pie -fno-stack-protector -Iinclude/kernel -mcmodel=kernel

build/classic.efi: $(call SRC_to_OBJ,$(MAIN)) $(OBJ)
	$(call PRINT_STEP_CC, "CC", $@)
	@$(CC) $(LDFLAGS) -o $@ $^
	@$(ARCH)-objcopy -R .comment -R .note -R .note.gnu.build-id $@

build/virt-addr.efi: $(call SRC_to_OBJ,boot/virt-addr-btldr.c) $(OBJ)
	$(call PRINT_STEP_CC, "CC", $@)
	@$(CC) $(LDFLAGS) -o $@ $^
	@$(ARCH)-objcopy -R .comment -R .note -R .note.gnu.build-id $@

build/kernel.elf: $(ELF_OBJ)
	$(call PRINT_STEP, "LD", $@)
	@ld -T./kernel/kernel.ld --build-id -o $@ $^
	@strip $@

build/vmkern.elf: $(ELF_OBJ)
	$(call PRINT_STEP, "LD", $@)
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
	@mformat -i $@@@2M              -F -n "NerOS"
	@mmd     -i $@@@2M              ::/EFI
	@mmd     -i $@@@2M              ::/EFI/BOOT
	@mcopy   -i $@@@2M $(CONF_BOOT) ::/EFI/BOOT/$(BOOT64)
	@mcopy   -i $@@@2M $(CONF_KERN) ::/$(KERNEL)

build/iso/efi.img: $(CONF_BOOT)  $(CONF_KERN)
	$(call PRINT_STEP_MSDOS, "DD", $@)
	@echo "" > $@
	@dd if=/dev/zero of=$@ bs=1M count=17 2> /dev/null
	
	$(call PRINT_STEP_MSDOS, "MSUTIL", $@)
	@mkfs.vfat $@              -F 16  > /dev/null
	@mmd   -i  $@              ::/EFI
	@mmd   -i  $@              ::/EFI/BOOT
	@mcopy -i  $@ $(CONF_BOOT) ::/EFI/BOOT/$(BOOT64)
	@mcopy -i  $@ $(CONF_KERN) ::/$(KERNEL)
	@mkdir -p  build/iso/EFI/BOOT

build/uefi.iso: build/iso/efi.img
	@printf "   $(CYAN)%-7s$(NC)  $(BOLD)%s$(NC)\n" "XORRISO" "$@"
	@xorriso -as mkisofs \
		-R -J -V "NerOS" \
		-e efi.img \
		-no-emul-boot \
		-append_partition 2 0xef $< \
		-isohybrid-gpt-basdat \
		-o $@ build/iso/ 2> /dev/null

ONESHELL:
img: build/uefi.img
	@printf "  $(GREEN) QEMU $(NC)  $(BOLD)  $<$(NC)\n"
	@qemu-system-x86_64 $(BIOS) \
		-drive file=$<,format=raw \
		-net none \
		$(QEMU)
	@tail -n 35 qemu.log
	@printf "\n\r"

iso: build/uefi.iso
	@printf "  $(GREEN) QEMU $(NC)  $(BOLD)  $<$(NC)\n"
	qemu-system-x86_64 $(BIOS) -cdrom $< -m 256M $(QEMU)
	@tail -n 35 qemu.log
	@printf "\n\r"

.ONESHELL:
clean:
	@for file in $(wildcard build/**/*.o) $(wildcard build/*.img); do
		printf "  $(RED)%-7s$(NC)  $(BOLD)%s$(NC)\n" "RM" "$$file"; \
		rm $$file; \
	done

help:
	@printf "$(GREEN)help                   $(YELLOW)Shows this help                        $(NC)\n"
	@printf "$(GREEN)init                   $(YELLOW)Creates essential files, Run it 1st    $(NC)\n"
	@printf "$(GREEN)clean                  $(YELLOW)Removes all build files                $(NC)\n"
	@printf "$(GREEN)build/iso/efi.img      $(YELLOW)Creates example OS ISO image sector    $(NC)\n"
	@printf "$(GREEN)build/uefi.img         $(YELLOW)Creates example OS image               $(NC)\n"
	@printf "$(GREEN)build/uefi.iso         $(YELLOW)Creates example OS ISO                 $(NC)\n"
	@printf "$(GREEN)img                    $(YELLOW)Run OS image                           $(NC)\n"
	@printf "$(GREEN)iso                    $(YELLOW)Run OS ISO                             $(NC)\n"

