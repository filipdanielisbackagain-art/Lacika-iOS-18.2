# hanoip hardware inventory

Values below are recorded from the user's Moto G60 running Android 12. "Reported" means the Android property or kernel interface returned that value; it is not automatically a verified hardware specification.

| Area | Verified / reported value | Evidence / source |
|---|---|---|
| Device codename | `hanoip` | `getprop ro.product.device` |
| Marketing model | `moto g(60)` | `getprop ro.product.model` |
| Android build | Android 12, build fingerprint recorded in the capture log | `getprop ro.build.fingerprint` |
| Qualcomm platform property | `sm6150` (reported property; exact silicon identity still requires corroboration) | `getprop ro.board.platform` |
| Hardware family property | `qcom` | `getprop ro.boot.hardware` |
| CPU architecture | AArch64 / ARMv8-A | `/proc/cpuinfo` |
| CPU implementer / part | `0x51` / `0x805` | `/proc/cpuinfo` |
| CPU count / topology | Pending; command output was truncated to the first 35 lines | Full CPU topology capture required |
| RAM | `MemTotal: 5779244 kB`; `MemAvailable: 2622136 kB` at capture time | `/proc/meminfo` |
| Device-tree directory | `/sys/firmware/devicetree/base` exists; direct file reads were denied in Termux | `ls -ld /proc/device-tree /sys/firmware/devicetree/base` |
| Device-tree model / compatible | Pending; access check failed from Termux | `/proc/device-tree/model`, `compatible` |
| Kernel command line | Pending; permission denied | `/proc/cmdline` |
| RAM reserved regions | Pending | Device tree / boot log |
| PSCI, GIC, timers | Pending | Device tree / boot log |
| Storage, display, touch, USB | Pending | Device tree / hardware inventory |
| GPU / firmware interface | Pending | Device tree / firmware metadata |
| Wi-Fi / Bluetooth | Pending | Device tree / Android inventory |
| Audio codec / routing | Pending | Device tree |

## Capture metadata

- Capture date: 2026-12-06
- Device: Motorola Moto G60, codename `hanoip`
- Android release: 12
- Build fingerprint: `motorola/hanoip_retailenq/hanoip:12/S2RIS32.32-20-9-9-2-3/f495e7-429de:user/release-keys`
- Collection environment: Termux, non-root access
- Limitations: `/proc/cmdline` was not readable; the device-tree directory exists but model/compatible reads were not available to the Termux process. CPU output was limited by `head -35`.

## Collection rules

Record commands, date, Android build fingerprint, and source file hashes alongside each collected value. Remove serial numbers, account identifiers, and other personal data before committing logs. Never guess register addresses, interrupt numbers, clock IDs, reset IDs, or memory ranges. Keep values marked pending until corroborated by a matching device tree, kernel source, or reproducible device output.
