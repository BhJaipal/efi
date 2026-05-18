#!/bin/bash
IMG=$1
CONF_BOOT=$2
CONF_KERN=$3
KERNEL=$4

CYAN=\\033[96m
BOLD=\\033[1m
NC=\\033[0m

print_step() {
	printf "   $CYAN%-10s$NC  $BOLD%s$NC\n" "$1" "$2"
}

IMG_HDD=$(losetup -f)
losetup $IMG_HDD $IMG
print_step mkfs.vfat $IMG_HDD
mkfs.vfat $IMG_HDD >/dev/null

if [[ ! -d build/iso_ ]]; then
	mkdir build/iso_
fi
print_step mount build/iso_
mount $IMG build/iso_
mkdir -p build/iso_/EFI/BOOT
cp $CONF_BOOT build/iso_/EFI/BOOT/BOOTX64.EFI
cp $CONF_KERN build/iso_/$KERNEL
sync
print_step umount build/iso_
umount build/iso_
losetup -d $IMG_HDD
sync
rm -r build/iso_
