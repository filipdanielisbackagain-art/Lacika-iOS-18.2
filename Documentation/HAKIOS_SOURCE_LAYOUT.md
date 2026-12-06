# HakiOS source layout and Lacika project mapping

Audit date: 2026-12-06  
Reference: https://github.com/oosexgang/hakios-xnu-kernel  
Reference documents: `Documentation/layout.md`, `Documentation/architecture.md`, `Documentation/porting.md`, `Documentation/building.md`, and `Documentation/features.md`.

This document describes the observed HakiOS layout and how Lacika-iOS-18.2 intends to organize equivalent responsibilities. It is an architecture plan, not a claim that the listed components have been implemented.

## 1. HakiOS source responsibilities

The current HakiOS tree separates the project into these major areas:

| HakiOS path | Responsibility | Lacika project area |
|---|---|---|
| `kernel/UPSTREAM`, `kernel/patches/`, `kernel/overlay/` | Pin Apple XNU, maintain focused changes, add files, assemble/export/check/build the XNU tree | `kernel/` |
| `arch/arm64/boot/` | UEFI loader, payload packing and ARM64 boot handoff | `loader/` |
| `arch/arm64/boot/dts/` | Board and SoC device descriptions | `devices/motorola/hanoip/dts/` |
| `arch/arm64/kernel/`, ARM64 headers/configuration | ARM64 machine-dependent support, CPU start/PSCI, GIC and related platform code | `kernel/` plus reviewed device-specific changes |
| `drivers/board/` | Physical hardware drivers | `drivers/board/` |
| `drivers/iokit/` | IOKit-compatible interfaces/stand-ins used by the port | `drivers/iokit/` |
| `include/board/`, `include/external/` | Shared driver and userspace headers | `include/` |
| `fs/apfs/`, `fs/ramfs/` | Filesystem support | `fs/` |
| `crypto/`, `security/amfi/` | Kernel cryptography and security compatibility layers | `crypto/`, `security/` |
| `init/`, `lib/` | Early boot programs and small supporting libraries | `userland/` |
| `components/` | Higher-level hardware/system integrations | `components/` |
| `darwin/` | Tools for preparing Darwin userspace images and related injected libraries | `darwin/` |
| `userland/` | Project-owned early userspace and minimal root filesystem | `userland/` |
| `tools/`, `workbench/` | Build/configuration/device tools and tests that can run without a phone | `tools/`, `tests/` |
| `devices/<name>/` and its `soc/` layer | Per-device and per-SoC configuration, drivers, status and UEFI details | `devices/motorola/hanoip/` |
| `build.config.*`, `Makefile` | Reproducible build configuration and entry points | root build files, when implemented |

HakiOS's current documentation describes a layered model: common project code, a SoC-family layer, a per-device layer, and a UEFI/firmware layer. Its device manifest pins external device and UEFI repositories. Lacika may begin as one repository, but it should preserve those logical boundaries.

## 2. Proposed Lacika repository layout

The following is the target organization. Directories marked planned are not yet implemented.

```text
Lacika-iOS-18.2/
├── kernel/
│   ├── UPSTREAM
│   ├── README.md
│   ├── patches/                 # planned: small, ordered XNU patches
│   ├── overlay/                 # planned: new files placed into XNU
│   └── scripts/                 # planned: assemble, export, verify, build
├── loader/
│   ├── README.md
│   ├── uefi/                    # planned: UEFI platform integration
│   └── xnuloader/               # planned: kernel payload and boot handoff
├── drivers/
│   ├── board/                   # planned: physical device drivers
│   └── iokit/                   # planned: IOKit-facing interfaces
├── include/
│   ├── board/                   # planned: shared board/driver headers
│   └── external/                # planned: documented compatibility headers
├── devices/
│   └── motorola/
│       └── hanoip/
│           ├── README.md
│           ├── device.conf      # planned
│           ├── configs/         # planned
│           ├── dts/             # planned: board.dts
│           ├── soc/             # planned: soc.conf and soc.dtsi
│           ├── drivers/         # planned: truly device-specific drivers
│           └── docs/
├── fs/                          # planned: filesystem support
├── crypto/                      # planned
├── security/                    # planned
├── components/                  # planned: system/hardware integrations
├── darwin/                      # planned: tools only; no Apple system images
├── userland/                    # planned: project-owned minimal userspace
├── tools/                       # planned: build, config, device and image checks
├── tests/                       # planned: host and emulator tests
└── Documentation/
```

Do not create empty copies of every HakiOS directory just to make the tree look complete. Add a directory when there is a specific, reviewed component and a test or document for it.

## 3. Boundaries that must remain clear

- **XNU core:** changes that are genuinely generic to the XNU port. Keep these small and independently reviewable.
- **SoC description:** facts shared by devices using the same verified silicon family: address ranges, interrupt controller, clocks, pins, power controllers and related IP blocks.
- **Board description:** facts unique to the Moto G60: panel, touch controller, PMIC wiring, GPIOs, storage configuration and other board-specific connections.
- **Driver implementation:** code for a hardware block. A driver may be reusable across devices only after its register layout, firmware protocol and initialization sequence are confirmed.
- **Loader/UEFI:** firmware environment and the handoff to XNU. It is a separate engineering problem from adapting XNU itself.
- **Darwin userspace:** separate from the kernel. Keep proprietary Apple files out of Git; do not treat a successful kernel build as proof that iOS userspace works.

## 4. Important HakiOS-to-Lacika distinction

The HakiOS reference tree contains device support for specific phones and SoCs. Its POCO X5 Pro package is not a Moto G60 package. The Moto G60's Snapdragon 732G is commonly identified with the SM7150 family; do not label it SM7325 merely because another HakiOS phone uses a Qualcomm 7-series chip.

Some Qualcomm IP blocks may be related across SoCs, but register maps, clock trees, power domains, firmware, memory reservations and board wiring must be checked independently. Reuse an existing driver only after its prerequisites and hardware generation match.

## 5. Evidence and status labels

Every component must be labelled honestly:

- **planned** — architecture proposed, no implementation.
- **researched** — source or hardware evidence reviewed, not yet tested.
- **implemented** — code exists, but may not have passed a test.
- **host-tested** — automated test passed without phone hardware.
- **QEMU-tested** — passed in a documented emulator configuration.
- **device-observed** — a specific log or behavior was observed on the named phone.
- **working** — repeatable test, exact revision and evidence are recorded.

Never promote a component to `working` from source inspection alone.
