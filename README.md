<p align="center">
  <img src="./CBC0A9B0-FD4D-45F2-B2A5-88C760B9AAC3.png" alt="NS2xUSBDirect logo" width="220">
</p>

# NS2xUSBDirect

**Plug in. Launch. Transfer.**

NS2xUSBDirect is a native USB MTP file transfer utility for Nintendo Switch 2, designed to make moving files between your computer and microSD Express card simple, fast and convenient.

No Wi-Fi. No FTP. No companion app.

> **Development preview:** Private development is ongoing. The first public release is planned as v1.0.0-Stable. Hardware compatibility and transfer speeds have not yet been verified.

## Features

- Automatic USB MTP connection on launch.
- Bidirectional file transfers between your computer and SD card.
- USB SuperSpeed support and asynchronous transfer buffering.
- Large-file handling and protected system paths.
- Graphical dashboard with connection status, storage capacity, transfer progress and speed.
- Console fallback and safe shutdown.

These are development features, not a hardware-verified release.

## Requirements

- Nintendo Switch 2 with a compatible homebrew environment.
- microSD Express card.
- USB data cable (SuperSpeed-capable recommended).
- Windows File Explorer or a compatible Linux MTP file manager, such as KDE Dolphin on SteamOS.

Final supported homebrew and operating system versions will be confirmed before release.

## Installation

Once the first stable release is available:

1. Download `NS2xUSBDirect.nro` from the Releases page.
2. Copy it to `sdmc:/switch/NS2xUSBDirect/NS2xUSBDirect.nro`.
3. Open your homebrew launcher and select NS2xUSBDirect.

## How to use

1. Launch NS2xUSBDirect and connect your Switch 2 to your computer using a USB data cable.
2. Open the MTP portable device in your computer's file manager.
3. Copy files and folders in either direction.
4. Wait for transfers to finish before pressing **+** to exit or disconnecting the cable.

MTP exposes portable storage rather than a conventional USB disk drive. No NAND access or title installation is provided.

## Development roadmap

| Milestone | Status |
| --- | --- |
| A — Foundation and CI | Complete |
| B — Bidirectional MTP and filesystem safety | Final safety verification pending |
| C — Performance and graphical interface | In development |
| D — Consolidated hardware testing | Planned |
| E — v1.0.0-Stable | Planned |

The latest verified host regression passed **4,646/4,646 checks**. Native graphical compilation and hardware validation remain pending.

## Credits and licensing

Built on [OunceMTP](https://github.com/venustrikes/ouncemtp), with its [ISC license and attribution](licenses/OunceMTP-ISC.txt) preserved. Developed using [ounce-devkit](https://github.com/ouncebrew/ounce-devkit).

See [upstream audit](docs/upstream.md) and [MTP integration notes](docs/mtp-import.md) for technical details. Final project licensing will be confirmed before public release.

---

Unofficial homebrew project. Not affiliated with or endorsed by Nintendo.
