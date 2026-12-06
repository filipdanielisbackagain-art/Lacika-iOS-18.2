# hanoip hardware inventory

Values below are recorded from the user's Moto G60 running Android 12. "Reported" means the Android property or kernel interface returned that value; it is not automatically a verified hardware specification.

| Area | Verified / reported value | Evidence / source |
|---|---|---|
| Device codename | `hanoip` | `getprop ro.product.device` |
| Marketing model | `moto g(60)` | `getprop ro.product.model` |
| Android build | Android 12, build fingerprint recorded in the capture log | `getprop ro.build.fingerprint` |
| Qualcomm platform property | `sm6150` (Android board-platform property) | `getprop ro.board.platform` |
| SoC model property | `SM7150` | `getprop ro.soc.model` |
| SoC family | `Snapdragon` | `/sys/devices/soc0/family` |
| SoC machine identifier | `SDMMAGPIE` | `/sys/devices/soc0/machine` |
| SoC ID / revision | `365` / `1.0` | `/sys/devices/soc0/soc_id`, `/sys/devices/soc0/revision` |
| Hardware family property | `qcom` | `getprop ro.boot.hardware` |
| CPU architecture | AArch64 / ARMv8-A | `/proc/cpuinfo` |
| CPU implementer / part | `0x51` / `0x805` | `/proc/cpuinfo` |
| CPU count | 8 CPUs; possible, present, and online are all `0-7` | `/sys/devices/system/cpu/{possible,present,online}` |
| CPU topology groups | CPUs 0-5: package 0, core IDs 0-5, capacity 471; CPUs 6-7: package 1, core IDs 0-1, capacity 1024 | Per-CPU `topology/physical_package_id`, `topology/core_id`, `cpu_capacity` |
| CPU frequency policies | CPUs 0-5: max 1,804,800 kHz; CPUs 6-7: max 2,304,000 kHz | `/sys/devices/system/cpu/cpufreq/policy*/related_cpus`, `cpuinfo_max_freq` |
| RAM | `MemTotal: 5779244 kB`; `MemAvailable: 2622136 kB` at capture time | `/proc/meminfo` |
| Device-tree directory | `/sys/firmware/devicetree/base` exists; direct file reads were denied in Termux | `ls -ld /proc/device-tree /sys/firmware/devicetree/base` |
| Device-tree model / compatible | Pending; directory exists but access is denied by Android permissions | `/sys/firmware/devicetree/base/{model,compatible}` |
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
- Additional capture: SoC family `Snapdragon`, machine `SDMMAGPIE`, SoC ID `365`, revision `1.0`; Android property `ro.soc.model=SM7150`; CPU possible/present/online all `0-7`.
- CPU topology capture: CPUs 0-5 form one reported topology package with capacity 471 and a 1,804,800 kHz policy; CPUs 6-7 form another reported package with capacity 1024 and a 2,304,000 kHz policy. These are Linux topology/capacity observations, not a substitute for the device tree's CPU nodes or a verified clock description.
- Limitations: `/proc/cmdline` was not readable; device-tree directory listing and model/compatible reads were denied to Termux by Android permissions. The SoC directory listing also exposed a protected serial-number entry; no serial number was read or recorded.

## Collection rules

Record commands, date, Android build fingerprint, and source file hashes alongside each collected value. Remove serial numbers, account identifiers, and other personal data before committing logs. Never guess register addresses, interrupt numbers, clock IDs, reset IDs, or memory ranges. Keep values marked pending until corroborated by a matching device tree, kernel source, or reproducible device output.
