# Hanoip Wi-Fi Hardware Inventory

Status: hardware discovery; no XNU Wi-Fi driver implemented.

## Device and source baseline

- Device: Motorola Moto G60, codename `hanoip`
- Android baseline: 12
- Matching Motorola kernel source tag: `MMI-S2RIS32.32-20-9-9-2-3`
- Source repository: https://github.com/MotorolaMobilityLLC/kernel-msm
- Source tag commit: `f6673a1302e3b9ca84c54e956ad4075d676fdf59`
- Device-tree source: `arch/arm64/boot/dts/qcom/sdmmagpie.dtsi`

## Confirmed runtime observations

Captured from the running phone through ADB/Termux:

- Platform device exists: `/sys/bus/platform/devices/18800000.qcom,icnss`
- Its driver symlink resolves to `/sys/bus/platform/drivers/icnss`
- `/sys/module` contains `icnss` and `wlan`
- `/vendor/lib/modules` contains `qca_cld3_wlan.ko`

These observations establish that the ICNSS platform driver is bound and that the running Android kernel exposes the WLAN module and a Qualcomm CLD3-family vendor WLAN module. The module filename alone does not establish the exact RF chipset, revision, or firmware version.

## Motorola device-tree findings

In `arch/arm64/boot/dts/qcom/sdmmagpie.dtsi`, the ICNSS node is:

- Compatible: `qcom,icnss`
- Register region: `0x18800000`, size `0x800000`
- Additional named regions: `smmu_iova_base` at `0xa0000000`, size `0x10000000`; `smmu_iova_ipa` at `0xb0000000`, size `0x10000`
- IOMMU reference: `apps_smmu`, stream ID/config cells `0x0240 0x1`
- Copy Engine interrupt entries: CE0 through CE11 (interrupt IDs 414 through 425 in this DTS)
- WLAN MSA memory: `0x100000`, backed by `wlan_msa_mem`
- Power dependencies: CX/MX, 1.8 V XO, 1.3 V RFA, and two 3.3 V supplies
- WLAN crash/fatal-error signaling through SMP2P

The same DTS contains a separate Bluetooth node compatible with `qca,wcn3990`. This is Bluetooth evidence only; it must not be used to identify the Wi-Fi radio as WCN3990.

## Preliminary architecture

The evidence supports this high-level path:

1. XNU platform integration discovers and powers the Qualcomm ICNSS/WLAN subsystem.
2. A WLAN transport/device layer handles the Qualcomm firmware interface, interrupts, DMA and IOMMU constraints.
3. A chipset-specific firmware protocol and command/data path provides 802.11 functionality.
4. An XNU networking interface connects the device to the network stack.

This is an architectural outline, not an implemented driver. Linux ICNSS/CLD3 code is a hardware-behavior reference only; Linux kernel APIs cannot be copied directly into XNU.

## Unknowns / next evidence required

- Exact WLAN chip identity and revision.
- WLAN firmware filenames, versions, loading/authentication flow and firmware ownership.
- CLD3 driver source revision and enabled build configuration for this exact Motorola tag.
- Full interrupt routing/trigger details and reset/power sequencing.
- DMA descriptor format, buffer ownership, cache coherency and IOMMU mappings.
- Firmware control protocol, data transport, scan/authentication/association flows.
- Regulatory data/calibration/NVRAM requirements and licensing constraints.

## Safety and implementation status

No register writes, firmware extraction, module unloading, driver binding changes, or flashing have been performed. Do not test experimental WLAN code on the phone. First complete source review and implement host-testable protocol/state-machine components; hardware bring-up requires a safe recovery plan and verified platform support.

## References

- Motorola kernel source at the matching firmware tag: https://github.com/MotorolaMobilityLLC/kernel-msm/tree/MMI-S2RIS32.32-20-9-9-2-3
- Device-tree file: https://github.com/MotorolaMobilityLLC/kernel-msm/blob/MMI-S2RIS32.32-20-9-9-2-3/arch/arm64/boot/dts/qcom/sdmmagpie.dtsi
