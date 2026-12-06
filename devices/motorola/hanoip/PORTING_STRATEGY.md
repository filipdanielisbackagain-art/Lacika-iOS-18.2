# Moto G60 (hanoip) — device adaptation strategy

Status: planning and source research  
Target: Motorola Moto G60, model XT2135-2 (verify exact board revision)  
SoC family: Snapdragon 732G / SM7150 family (confirm exact compatible string and silicon details from the live device tree)

This plan follows the layered approach documented by HakiOS. It does not claim that HakiOS already supports the Moto G60.

## 1. Keep common, SoC and board code separate

### Common XNU port
Contains generic XNU changes, ARM64 code shared by the port, the loader interface, shared driver frameworks and common tests. It must not contain Moto G60 register addresses or panel wiring.

### SoC layer
Contains facts and drivers shared by devices using the same verified SoC/IP configuration. For hanoip, first establish the exact compatible strings and platform blocks from its device tree and matching Motorola kernel sources. Do not copy HakiOS's SM7325/SC7280 SoC data into this layer.

### Hanoip board layer
Contains the Moto G60's actual board wiring and parts: panel, touch controller, PMIC connections, GPIOs, regulators, storage and other device-specific facts.

## 2. Required evidence before writing hardware code

Collect and preserve, with personal identifiers removed:

1. Live flattened device tree (FDT) and decompiled DTS.
2. Android build fingerprint and exact device model/board revision.
3. CPU nodes, MPIDR values, CPU topology and PSCI method.
4. RAM ranges and reserved-memory nodes.
5. GIC version and interrupt descriptions.
6. ARM architectural timer information.
7. Clock, reset, power-domain, pinctrl and regulator descriptions.
8. UFS/eMMC controller and storage layout.
9. Display controller, DSI panel and framebuffer information.
10. Touch controller and its bus, pins, reset and interrupt.
11. GPU, SMMU and firmware-memory requirements.
12. Wi-Fi, Bluetooth, audio DSP and other peripheral identifiers.

For each fact, record its source path/node, source file hash, and whether it is directly observed or inferred. A value missing from the device tree must remain unknown until corroborated by matching source or reliable hardware documentation.

## 3. Bring-up order

### H0 — Board description only
Create a minimal board description from verified DTS data. Start with no optional peripheral features enabled. Run schema/consistency checks.

### H1 — Loader and handoff research
Understand the phone's existing boot chain and whether a separately verified UEFI path exists. Document the expected memory map, reserved payload area, framebuffer handoff and device-tree handoff. Do not write to device partitions.

### H2 — Minimal kernel platform
Study and test the smallest possible ARM64 path: exception level assumptions, early memory setup, CPU identification, PSCI, GIC and timer. Use QEMU/host tests for generic logic. QEMU success does not prove phone compatibility.

### H3 — Display through existing framebuffer
If a trusted loader can provide a valid framebuffer, first use that handoff rather than immediately programming the panel or display controller. Verify logging and memory ownership.

### H4 — One hardware feature at a time
Only after the minimal kernel is stable, research a single feature and its dependencies. Start with read-only identification where possible. Add a driver only when its register map, clocks, resets, power and firmware requirements are understood. Test and record each feature independently.

### H5 — Darwin userspace
Treat userspace as a separate milestone. First prove the kernel can launch a tiny project-owned test process. Investigate Darwin compatibility and legally obtained user-provided files separately. Do not include proprietary Apple system files in the repository.

## 4. Driver reuse rules

A HakiOS driver is not automatically compatible because both phones use Qualcomm or an Adreno GPU.

Before reusing a driver, verify:
- exact compatible string and hardware generation;
- register offsets and block revision;
- clocks, resets, regulators and power domains;
- interrupt wiring and DMA/IOMMU behavior;
- firmware format and memory reservation;
- required kernel interfaces and license;
- a test that can detect a wrong match safely.

If any required item is unknown, leave the feature disabled and mark it **research required**.

## 5. Safety and test policy

- Use source review, host tests and QEMU first.
- Do not flash experimental kernels, UEFI images, boot images or recovery images.
- Do not write to boot, vendor_boot, recovery, userdata or other partitions as part of this phase.
- A RAM-only boot is not assumed to be safe until the exact chain, image format and recovery path are independently verified.
- Keep stock firmware and a tested recovery route available before any future physical experiment.
- Never describe the Moto G60 as supported or booting until repeatable evidence exists.

## 6. First deliverables

- [ ] Exact live DTS/FDT collected and hashed.
- [ ] SoC and board compatible strings documented.
- [ ] Memory, PSCI, GIC and timer facts cross-checked.
- [ ] Hanoip board description passes structural checks.
- [ ] No optional device drivers enabled yet.
- [ ] Reference build and QEMU test environment reproduced.
- [ ] First minimal-kernel test plan reviewed.
