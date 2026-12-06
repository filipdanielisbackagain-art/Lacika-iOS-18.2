# Lacika-iOS-18.2

An experimental native Darwin/XNU research project targeting the Motorola Moto G60 (`hanoip`, XT2135-2).

## Project goal

Study the architecture used by [HakiOS](https://github.com/oosexgang/hakios-xnu-kernel) and investigate what is required to bring an XNU-based Darwin kernel to the Moto G60's Qualcomm Snapdragon 732G platform.

This repository is a research and device-porting workspace. It is **not yet a bootable operating system**, and it does not contain Apple's proprietary iOS system image, firmware, or private source code.

## Target device

| Item | Target |
|---|---|
| Device | Motorola Moto G60 |
| Codename | hanoip |
| Model | XT2135-2 |
| SoC | Qualcomm Snapdragon 732G (SM7150 family) |
| CPU architecture | ARM64 |
| GPU | Qualcomm Adreno 618 |
| Existing platform | Android 12 |
| Bootloader | Unlocked (reported by project owner) |

Hardware details must be verified against the device's own device tree, boot logs, and firmware before implementing drivers.

## Requirements

### For source research and QEMU development

- A Linux development environment (a Linux PC or a suitable Linux virtual machine is recommended).
- Git for retrieving and tracking source code.
- A supported ARM64 cross-compilation toolchain; the exact compiler version will be pinned after the HakiOS/XNU build audit.
- Build utilities such as Make and Python 3; additional dependencies will be documented after the build system is confirmed.
- Enough free disk space for source trees, toolchains, build outputs, and logs. A full kernel development checkout can be large.
- QEMU for initial testing where the selected XNU configuration supports it.

### For future Moto G60 device testing

- Motorola Moto G60 (`hanoip`, XT2135-2) with an unlocked bootloader (the project owner reports this requirement is already met).
- A computer with working ADB and Fastboot tools.
- A reliable USB data cable and USB debugging enabled when Android is running.
- A verified stock firmware package and a tested recovery method kept available before any device experiment.
- A complete backup of important personal data.

**Important:** an unlocked bootloader is not proof that an experimental kernel is compatible. Do not flash project builds to boot, vendor_boot, recovery, or other partitions. Device testing is not part of the current phase; begin with source analysis and QEMU. Any future device test needs a verified, non-destructive boot method and a recovery plan.

## Development principles

- Use HakiOS as the primary architectural reference; do not copy code without checking its source, revision, and license.
- Keep upstream XNU-derived work under its applicable Apple Public Source License terms.
- Record every third-party component and its license before importing it.
- Develop and test in QEMU first wherever possible.
- Keep experimental work separate from Android boot, recovery, and vendor partitions.
- Never describe an untested component as working.

## Current status

**Research scaffold — no Moto G60 XNU boot is claimed.**

- [x] Repository created
- [x] Initial project documentation
- [ ] HakiOS architecture and license audit
- [ ] Moto G60 hardware and boot-chain inventory
- [ ] QEMU baseline build and test
- [ ] hanoip platform design
- [ ] Device-specific driver investigation
- [ ] RAM-only boot investigation (only after a verified boot path exists)

See [Documentation/ROADMAP.md](Documentation/ROADMAP.md) and [devices/motorola/hanoip/README.md](devices/motorola/hanoip/README.md).

## Important

This project is independent and is not affiliated with or endorsed by Apple or Motorola. Darwin, XNU, iOS, and related names identify the technologies being studied. No Apple firmware or proprietary iOS files should be committed to this repository.