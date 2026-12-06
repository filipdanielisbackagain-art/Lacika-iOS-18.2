# License and third-party source tracking

Do not apply one blanket license to every file in this repository. Different components may have different obligations.

## Rules

- XNU-derived source and patches must retain the applicable Apple Public Source License 2.0 terms and required notices.
- HakiOS files must retain their original license and copyright notices. Check the upstream license and file headers before copying or adapting anything.
- Third-party code keeps its own license; record its origin, version or commit, local path, and required notices here before importing it.
- Device firmware, proprietary blobs, IPSW contents, and extracted Apple system files must not be committed just because they are needed for local experiments.
- If a component's origin or redistribution terms are unclear, mark it **TO VERIFY** and do not redistribute it.

## Initial source references

| Component | Source | License status |
|---|---|---|
| Apple XNU | https://github.com/apple-oss-distributions/xnu | APSL 2.0; verify exact source revision and notices |
| HakiOS XNU reference | https://github.com/oosexgang/hakios-xnu-kernel (audited 2026-12-06) | Current upstream XNU base: `xnu-12377.121.6`, commit `ac9718fb1af618d5ce8678d0dc6e8a58f252216f`; verify again before each comparison |
| Moto G60 device data | Target device / applicable Motorola sources | TO VERIFY per file and origin |

## HakiOS license distinctions

The audited HakiOS repository distinguishes its own MIT-licensed work from XNU-derived patches/files under APSL 2.0 and from separately licensed third-party components. Its `NOTICE.md`, `THIRD_PARTY_LICENSES.md`, `COMPLIANCE.md`, and individual file headers must be checked before any file is copied or adapted. Do not apply MIT to XNU-derived work, and do not assume every HakiOS file has the same license.

## Imported components

No third-party source files have been imported into this repository yet. The XNU tag above is a recorded source baseline only. Add entries here before the first import.