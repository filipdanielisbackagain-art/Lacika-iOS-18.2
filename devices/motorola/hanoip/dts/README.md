# hanoip device-tree work

This directory is reserved for reviewed Moto G60 device descriptions.

Planned files:
- `board.dts` — Moto G60-specific board facts.
- `soc/soc.dtsi` — SoC-family facts only after the exact silicon/platform identity is verified.

Do not create guessed register addresses, interrupt numbers, clock offsets, memory regions, panel modes or GPIO assignments. Derive values from the live device tree and corroborate them with matching vendor sources where required.

No DTS values are implemented or verified in this directory yet. See [PORTING_STRATEGY.md](../PORTING_STRATEGY.md).
