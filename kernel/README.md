# XNU kernel work

This directory tracks the upstream XNU baseline and the changes that may eventually be needed for Lacika-iOS-18.2.

**Status: source baseline selected; no XNU source has been imported, patched, built, or booted for hanoip.**

## Selected upstream baseline

See [UPSTREAM](UPSTREAM). The initial reference is the exact XNU tag and commit currently pinned by the HakiOS kernel project:

- Upstream: https://github.com/apple-oss-distributions/xnu
- Tag: `xnu-12377.121.6`
- Commit: `ac9718fb1af618d5ce8678d0dc6e8a58f252216f`
- Architectural reference: https://github.com/oosexgang/hakios-xnu-kernel

Do not silently update this pin. A future version change must be reviewed, rebuilt, and recorded as a deliberate project decision.

## HakiOS layout mapping

See [Documentation/HAKIOS_SOURCE_LAYOUT.md](../Documentation/HAKIOS_SOURCE_LAYOUT.md) for the audited source map and the planned Lacika directory boundaries. Keep XNU patches, new XNU overlay files, the loader, shared drivers, SoC data, board data, Darwin image tools, and project-owned userspace as separate responsibilities.

## How we will adapt it

We will keep upstream source separate from our own work. The intended organization is:

- `UPSTREAM`: exact Apple source URL, tag, and commit.
- `patches/`: small, topic-specific patches to Apple files, with a series/order file.
- `overlay/`: new files or replacements that belong at paths inside the XNU tree.
- `../devices/motorola/hanoip/`: board description and device-specific configuration.
- `../Documentation/`: test evidence, hardware findings, and design decisions.

This is a proposed organization, not a claim that the patch tooling or directories already exist.

### Adaptation stages

1. **Audit the baseline.** Read the selected XNU release, its ARM64 platform code, build configuration, and license notices.
2. **Reproduce the reference build.** Follow HakiOS's documented build environment and QEMU procedure in a separate working checkout. Record tool versions, exact commands, logs, and output hashes.
3. **Separate generic from device-specific work.** Keep generic XNU changes out of the hanoip device package. Put board facts in device data; add a driver only when its hardware interface is understood and tested.
4. **Describe hanoip from evidence.** Use the live device tree, vendor kernel sources, and boot logs. Do not invent memory addresses, interrupt numbers, clock registers, or driver compatibility.
5. **Make one small change at a time.** Explain each patch, preserve upstream notices, run syntax/build checks, and test in QEMU or a suitable host harness before considering hardware.
6. **Review the boot handoff separately.** XNU source changes alone do not provide a bootloader, UEFI environment, device tree handoff, or working phone drivers.

## Important platform distinction

HakiOS's current ARM64 build configuration uses Apple's `ARM64` architecture and `BCM2837` machine configuration as a generic starting point. That does **not** mean the resulting kernel already supports the Moto G60. The hanoip port still needs verified platform initialization, interrupt/timer support, memory mapping, and device drivers.

## Build and storage policy

Do not start a full source build on the Moto G60 or in a storage-constrained Termux environment. Use a Linux PC or a suitably provisioned Linux VM for the reference build. First estimate the checkout, SDK, dependency, and build-output space. Do not download large source trees until the available disk space and toolchain are confirmed.

The HakiOS build guide currently documents Linux requirements including Python 3.12+, Clang 19+, GNU make/build tools, and an iPhoneOS SDK/Mach-O toolchain. Treat its exact dependency list as version-specific and re-check it before building.

## Safety

- QEMU and host tests first.
- Do not flash an experimental kernel, loader, or image to boot, vendor_boot, recovery, or another partition.
- An unlocked bootloader does not prove that a kernel is compatible.
- No Moto G60 boot is claimed until a reproducible test log demonstrates it.
- Do not commit IPSW contents, Apple firmware, phone firmware blobs, private Apple source, or extracted proprietary system images.

## License handling

XNU-derived changes must follow Apple's APSL 2.0 and preserve the original notices. HakiOS's own files and third-party components have their own license terms; do not assume the entire HakiOS repository has one license. See [Documentation/LICENSES.md](../Documentation/LICENSES.md).
