# Motorola Moto G60 — hanoip

This directory is reserved for the Moto G60 platform adaptation.

## Target identity
- Manufacturer: Motorola
- Device: Moto G60
- Codename: hanoip
- Model reported by project owner: XT2135-2
- SoC: Qualcomm Snapdragon 732G (SM7150 family)
- CPU: ARM64
- GPU: Adreno 618
- Android baseline reported by project owner: Android 12

These are starting identifiers, not a complete hardware description. Confirm the exact board, memory map, peripherals, and firmware versions from the target device before writing platform code.

## Planned contents
- `config/` — device-specific build configuration.
- `dts/` — reviewed device-tree sources or project-specific adaptations.
- `drivers/` — hanoip-specific driver glue and platform drivers.
- `docs/` — hardware inventory, boot flow, and test results.

## Current state

No Moto G60 XNU driver is claimed to work yet. The first task is to compare the actual hanoip device tree and boot environment with the platform assumptions in HakiOS. The POCO X5 Pro / SM7325 port is a reference only; it is not a drop-in Moto G60 port.

## Safety

Do not flash experimental kernels, EFI images, or system images to boot, vendor_boot, recovery, or other partitions. Begin with source review and QEMU. Any later device test must have a verified RAM-only boot procedure and a recovery plan.