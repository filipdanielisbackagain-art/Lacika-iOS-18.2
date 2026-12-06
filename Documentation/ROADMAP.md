# Development roadmap

This roadmap tracks verified work. A checked item means the work has been completed and documented, not merely planned.

## Phase 0 — Repository and source audit
- [x] Create the project repository.
- [ ] Identify the exact HakiOS upstream repository and pinned revision.
- [ ] Read its architecture, device-porting, build, and compliance documentation.
- [ ] Record the XNU base revision and all applicable licenses.
- [ ] Decide which HakiOS components can be reused and which must be independently adapted.

## Phase 1 — Moto G60 hardware inventory
- [ ] Record the exact model and board revision.
- [ ] Collect the device tree from the running Android system or official firmware.
- [ ] Identify memory layout, reserved regions, interrupt controller, timers, clocks, power domains, and storage.
- [ ] Identify display, touch, USB, audio, Wi-Fi, Bluetooth, and GPU hardware.
- [ ] Record bootloader and firmware constraints without changing partitions.

## Phase 2 — Reproducible development baseline
- [ ] Document supported host environments and required toolchains.
- [ ] Build the upstream/reference open kernel path in QEMU.
- [ ] Save build logs and exact source revisions.
- [ ] Add automated checks for patches, configuration, and documentation.

## Phase 3 — hanoip platform adaptation
- [ ] Create a device configuration based on verified hardware data.
- [ ] Define the platform initialization sequence.
- [ ] Port only drivers supported by documented hardware interfaces.
- [ ] Test each subsystem independently.
- [ ] Keep all device boot experiments RAM-only until the boot chain is understood and validated.

## Phase 4 — Darwin userspace research
- [ ] Separate open-source kernel work from proprietary operating-system components.
- [ ] Document what userspace components are legally and technically available.
- [ ] Do not commit IPSW contents, firmware blobs, private Apple code, or extracted system images.
- [ ] Test only with files the user is entitled to use and keep those files outside this repository.

## Definition of done

A feature is marked working only when there is a reproducible build or test, the exact hardware/software revision is recorded, and the result is documented with logs.