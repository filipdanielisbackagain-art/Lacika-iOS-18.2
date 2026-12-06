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
| SoC chip name | `SM7150` | `/sys/devices/soc0/chip_name` |
| SoC chip family field | `0x60` | `/sys/devices/soc0/chip_family` |
| Hardware platform field | `IDP` | `/sys/devices/soc0/hw_platform` |
| Platform subtype | `Unknown` | `/sys/devices/soc0/platform_subtype` |
| SoC driver cluster-count field | `0x1` (meaning not yet interpreted; keep distinct from Linux CPU topology groups) | `/sys/devices/soc0/num_clusters` |
| SoC vendor | `Qualcomm` | `/sys/devices/soc0/vendor` |
| SoC machine identifier | `SDMMAGPIE` | `/sys/devices/soc0/machine` |
| SoC ID / revision | `365` / `1.0` | `/sys/devices/soc0/soc_id`, `/sys/devices/soc0/revision` |
| Hardware family property | `qcom` | `getprop ro.boot.hardware` |
| CPU architecture | AArch64 / ARMv8-A | `/proc/cpuinfo` |
| CPU implementer / part | `0x51` / `0x805` | `/proc/cpuinfo` |
| CPU count | 8 CPUs; possible, present, and online are all `0-7` | `/sys/devices/system/cpu/{possible,present,online}` |
| CPU topology groups | CPUs 0-5: package 0, core IDs 0-5, capacity 471; CPUs 6-7: package 1, core IDs 0-1, capacity 1024 | Per-CPU `topology/physical_package_id`, `topology/core_id`, `cpu_capacity` |
| CPU frequency policies | CPUs 0-5: 300,000–1,804,800 kHz; CPUs 6-7: 300,000–2,304,000 kHz | `/sys/devices/system/cpu/cpufreq/policy*/related_cpus`, `scaling_available_frequencies` |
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
- Additional capture: SoC family `Snapdragon`, machine `SDMMAGPIE`, SoC ID `365`, revision `1.0`; chip name `SM7150`, chip-family field `0x60`, hardware-platform field `IDP`, platform subtype `Unknown`, `num_clusters=0x1` (semantics not yet established), vendor `Qualcomm`; Android property `ro.soc.model=SM7150`; CPU possible/present/online all `0-7`.
- CPU topology capture: CPUs 0-5 form one reported topology package with capacity 471 and a 1,804,800 kHz maximum policy; CPUs 6-7 form another reported package with capacity 1024 and a 2,304,000 kHz maximum policy. Available operating points were captured: policy0 (CPUs 0-5) = 300000, 576000, 768000, 1017600, 1248000, 1324800, 1497600, 1612800, 1708800, 1804800 kHz; policy6 (CPUs 6-7) = 300000, 652800, 806400, 979200, 1094400, 1209600, 1324800, 1555200, 1708800, 1843200, 1939200, 2169600, 2208000, 2304000 kHz. These are Linux observations, not a substitute for the device tree's CPU nodes or a verified XNU clock description.
- Limitations: `/proc/cmdline` was not readable; device-tree directory listing and model/compatible reads were denied to Termux by Android permissions. The SoC directory listing also exposed a protected serial-number entry; no serial number was read or recorded.

## Collection rules

Record commands, date, Android build fingerprint, and source file hashes alongside each collected value. Remove serial numbers, account identifiers, and other personal data before committing logs. Never guess register addresses, interrupt numbers, clock IDs, reset IDs, or memory ranges. Keep values marked pending until corroborated by a matching device tree, kernel source, or reproducible device output.
