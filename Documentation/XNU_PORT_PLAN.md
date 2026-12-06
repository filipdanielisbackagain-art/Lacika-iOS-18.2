# XNU adaptation plan for Moto G60 (hanoip)

This plan is based on an audit of the current HakiOS kernel repository on 2026-12-06. It records a development approach, not completed porting work.

## Verified reference facts

- HakiOS repository: https://github.com/oosexgang/hakios-xnu-kernel
- Apple XNU repository: https://github.com/apple-oss-distributions/xnu
- HakiOS currently pins XNU tag `xnu-12377.121.6` at commit `ac9718fb1af618d5ce8678d0dc6e8a58f252216f`.
- HakiOS separates the assembled upstream XNU tree from its patches and added files.
- HakiOS's current generic ARM64 build configuration selects `ARM64`, `BCM2837`, and plain `arm64` (not `arm64e`).
- HakiOS documents a QEMU path and a separate phone-porting path.

The full source-layout mapping and Lacika directory plan is in [HAKIOS_SOURCE_LAYOUT.md](HAKIOS_SOURCE_LAYOUT.md). The device-specific staged plan is in [PORTING_STRATEGY.md](../devices/motorola/hanoip/PORTING_STRATEGY.md).

## What this means for hanoip

The Moto G60 is not the Raspberry Pi 3 and is not the POCO X5 Pro. The HakiOS `BCM2837` machine configuration is a build starting point used by that project; it does not supply Moto G60 hardware support. The Moto G60's own device tree and hardware evidence must determine the board data and driver requirements.

## Milestones

### XNU-0 — Baseline and compliance
- [x] Identify the HakiOS repository.
- [x] Record its current XNU tag and exact commit.
- [x] Read HakiOS architecture, build, kernel, and Qualcomm porting documentation.
- [ ] Review the complete upstream XNU license and notices before importing source.
- [ ] Record the exact HakiOS revision used for each future comparison.

### XNU-1 — Reproduce the reference environment
- [ ] Check available disk space on the development PC/VM.
- [ ] Confirm Linux distribution, Python, Clang/LLVM, linker, GNU awk, and required build tools.
- [ ] Confirm the SDK and Mach-O toolchain requirements for the pinned XNU release.
- [ ] Build the HakiOS open kernel path in QEMU using its own documented instructions.
- [ ] Save full logs, command lines, tool versions, and output hashes.
- [ ] Do not modify the Moto G60 or its partitions during this milestone.

### XNU-2 — Understand the ARM64 platform layer
- [ ] Map the XNU ARM64 startup and exception-handling path.
- [ ] Identify the platform-expert and machine-dependent code used by the reference build.
- [ ] Understand CPU bring-up, PSCI, GIC, timers, memory map, and device-tree handoff.
- [ ] Mark which parts are generic and which depend on HakiOS's loader or board data.

### XNU-3 — Gather hanoip evidence
- [ ] Collect the Moto G60 live device tree and convert it to readable DTS.
- [ ] Identify CPU topology, PSCI method, interrupt controller, timer, RAM and reserved regions.
- [ ] Identify peripheral address ranges, clocks, power domains, storage, display, and touch.
- [ ] Cross-check findings against the matching Motorola kernel source and boot logs.
- [ ] Record source and hashes; redact personal identifiers.

### XNU-4 — First hanoip-specific changes
- [ ] Create a minimal board description from verified data.
- [ ] Keep optional driver features disabled initially.
- [ ] Add only the minimum platform code needed for a controlled bring-up.
- [ ] Add one patch or driver at a time, with a test and evidence for each.
- [ ] Validate builds and host/QEMU tests before any physical-device experiment.

## Exit criteria

The reference baseline is reproducibly built and tested; the Moto G60's board facts are sourced; all changes are reviewable and license-tracked; and no unverified device support is described as working.
