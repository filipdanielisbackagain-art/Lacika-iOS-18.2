# Qualcomm WLAN research — Moto G60 (hanoip)

This directory records the investigation and planned native XNU WLAN-driver work for the Moto G60. It is a research scaffold, **not a working driver**.

## Confirmed device observations

Collected from the stock Android 12 installation:

- Qualcomm WLAN Linux module is loaded as `wlan`; the reported module size was 7,393,280 bytes.
- The WLAN driver was previously identified on-device as Qualcomm `qca_cld3_wlan`, version `5.2.022.9Z`.
- The Qualcomm connectivity platform driver is `icnss`; the platform device observed was `18800000.qcom,icnss`.
- The vendor WLAN configuration is `/vendor/etc/wifi/WCNSS_qcom_cfg.ini`.
- The vendor init configuration references `wcnss-service`, starts `cnss-daemon`, sets `wifi.interface=wlan0`, and starts `wpa_supplicant`.
- `cnss-daemon`, `wificond`, `qrtr-ns`, and WCNSS-related kernel threads were observed running.
- The init configuration references `/vendor/firmware_mnt` and `/persist/WCNSS_qcom_wlan_nv.bin`.

These observations identify parts of the stock Linux/Android stack. They do **not** yet establish the exact WLAN chipset revision, firmware image names, register map, bus protocol, DMA layout, interrupt routing, or complete firmware boot sequence.

## Design boundary

The stock `qca_cld3_wlan` Linux module and Android daemons cannot be used as a native XNU driver. The goal is to investigate and implement a native XNU-side device driver and networking integration for the actual Moto G60 hardware.

Before hardware access or implementation, document and verify:

1. Exact WLAN chipset and its connection to the SoC (bus/transport and device-tree description).
2. Register and interrupt resources from trustworthy device-tree, kernel-source, or hardware documentation.
3. Firmware files, versions, loading protocol, calibration/NV requirements, and redistribution rights.
4. DMA/IOMMU requirements, memory ownership, power sequencing, reset, clocks, and runtime power management.
5. Qualcomm control/data transport and firmware command/event protocol, including any QRTR/QMI dependencies.
6. TX/RX descriptor formats, packet buffers, regulatory handling, security, and networking-stack integration.
7. Licensing and provenance for every source file and firmware component.

Do not infer register addresses, chipset identity, firmware protocol, or feature support from configuration names alone. Do not copy assumptions from another Qualcomm device.

## Planned source layout

- `QualcommWCNSS.hpp` — future interface and hardware notes.
- `QualcommWCNSS.cpp` — future implementation.
- `firmware/README.md` — firmware inventory, provenance, and licensing notes.

Source files should only be added when their interfaces and hardware assumptions are supported by evidence. Do not commit proprietary firmware blobs, calibration data, device secrets, or personal identifiers.

## Current status

- [x] Initial stock Android WLAN-stack reconnaissance.
- [ ] Confirm exact WLAN chipset and hardware transport.
- [ ] Identify firmware and calibration dependencies.
- [ ] Obtain authoritative register, interrupt, and DMA information.
- [ ] Write a reviewed XNU driver design.
- [ ] Implement a minimal probe/initialization path.
- [ ] Validate TX/RX and networking integration on hardware.

**Status: research phase. No native XNU WLAN driver is implemented yet.**
