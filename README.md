# NS2xUSBDirect

**Plug in. Launch. Transfer.**

Native USB MTP file transfer utility for Nintendo Switch 2. Target: direct bidirectional microSD Express access from Windows Explorer and compatible Linux file managers, without Wi-Fi or a companion application.

## Status
Private development; no functional release yet. Target v1.0.0-Stable. Actual USB speed and device-mode compatibility remain unverified.

## Planned usage
1. Install `NS2xUSBDirect.nro` under `sdmc:/switch/NS2xUSBDirect/` once released.
2. Launch from a compatible homebrew environment and connect a USB data cable.
3. Open the portable MTP device on the computer and transfer files.
4. Stop transfers before exiting.

## Development
A: audit and CI; B: bidirectional MTP; C: throughput and GUI; D: regression and hardware verification; E: stable release.

SD-only scope; no NAND access or title installation. Protect system paths, use bounded buffers and 64-bit sizes, stage incomplete uploads, and verify safe disconnects. See `docs/upstream.md` for dependency decisions. SDK and hardware requirements will be finalized after validation.

Unofficial homebrew; not affiliated with Nintendo.
