# efi

EFI headers in GNU & Linux headers style

And Bootloader utilities

## Project structure

```
efi
├── boot (minimal Bootloaders)
├── build                               (compiled outputs and bootables)
│  ├── boot
│  │  └── *.o
│  │
│  ├── config                           (configurations)
│  │  ├── BOOT=path:to:file.efi
│  │  └── KERN=path:to:file.elf
│  │
│  ├── iso
│  │  ├── EFI                           (recommended to exist)
│  │  │  └── BOOT                       (recommended to exist)
│  │  └── efi.img
│  │
│  ├── kernel
│  │  └── *.o
│  │
│  ├── src                              (bootloader utils compiled)
│  │  └── *.o
│  │
│  ├── uefi.img
│  ├── uefi.iso
│  ├── *.efi
│  └── *.elf
│
├── kernel                              (example kernel)
│  ├── *.c
│  ├── kernel.ld                        (no virtual address)
│  └── vmkern.ld                        (virtual addressing)
│
├── include                             (efi utils headers)
│  ├── kernel                           (example kernel header)
│  │  └── *.h
│  └── *.h
│
├── LICENSE
├── Makefile
├── qemu.log
├── README.md
└── src
```
