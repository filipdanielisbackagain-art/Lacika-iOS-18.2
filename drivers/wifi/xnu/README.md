# XNU / IOKit adapter scaffold

This directory contains the first XNU-facing shell for the Qualcomm WCNSS
Wi-Fi driver.

## Files

- `QualcommWCNSSController.hpp`: declares an IOKit `IOService` subclass.
- `QualcommWCNSSController.cpp`: contains a deliberately fail-closed
  `start()` implementation.

## Current status

**Not a functional driver.** The adapter currently refuses to start and does
not claim the WLAN device. This is intentional: no verified Moto G60 WLAN
device-matching personality, hardware transport, register map, interrupt
resource, DMA configuration, power sequence, or firmware upload protocol has
been established.

The common driver core in the parent directory is not yet connected to an
IOKit hardware backend.

## Before enabling device startup

1. Confirm the exact WLAN chipset and hardware revision for hanoip.
2. Inspect the matching device-tree node and determine the actual bus/transport.
3. Verify MMIO, interrupt, DMA/IOMMU, clocks, reset, and power resources.
4. Identify the correct firmware and calibration/NV data, including licensing.
5. Implement a concrete `PlatformOps` backend and connect it to the core.
6. Add a device personality that matches only the verified hardware.
7. Build against the exact XNU/iOS kernel headers and configuration intended
   for this port; run static checks and tests before any device experiment.

Do not change `start()` to return success merely to make the driver appear
loaded. A successful IOKit start must mean that the hardware was initialized
and resources are managed correctly.

## Build note

This directory is source scaffolding only. The repository does not yet define
a complete XNU kernel build target for this driver. These files have not been
compiled against the target XNU tree.
