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
| HakiOS | https://github.com/oosexgang/hakios-xnu-kernel | Audit upstream NOTICE, LICENSE files, file headers, and third-party table before reuse |
| Moto G60 device data | Target device / applicable Motorola sources | TO VERIFY per file and origin |

## Imported components

No third-party source files have been imported into this repository yet. Add entries here before the first import.