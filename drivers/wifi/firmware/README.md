# WLAN firmware and calibration inventory

This directory is reserved for documentation about firmware required by the Moto G60 Qualcomm WLAN device.

## Observed references

- Android vendor configuration: `/vendor/etc/wifi/WCNSS_qcom_cfg.ini`
- Android init configuration references `/vendor/firmware_mnt` and `/persist/WCNSS_qcom_wlan_nv.bin`.
- The device's `/vendor/etc/wifi/` listing included `aoa_cldb_falcon.bin` and `aoa_cldb_swl14.bin`. Their exact role in this device's WLAN startup has not yet been verified.

The actual WLAN firmware image and its loading sequence have **not** been identified conclusively.

## Rules

- Do not commit proprietary firmware, calibration/NV files, or extracted blobs without confirming redistribution permission.
- Record exact filename, version, cryptographic hash, source, applicable hardware revision, and license only after verifying them.
- Keep calibration data and device-specific secrets out of the repository.
- Do not assume a file is WLAN firmware merely because its name contains `wlan`, `WCNSS`, or `CLDB`.

**Status: inventory pending.**
