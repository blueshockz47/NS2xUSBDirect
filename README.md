<p align="center">
  <img src="./CBC0A9B0-FD4D-45F2-B2A5-88C760B9AAC3.png" alt="NS2xUSBDirect logo" width="220">
</p>

# NS2xUSBDirect

**Plug in. Launch. Transfer.**

NS2xUSBDirect is an **SD-only** USB MTP file transfer utility for Nintendo Switch 2, designed to make moving files between your computer and microSD Express card simple, fast and convenient.

No Wi-Fi. No FTP. No companion app.

> **v0.4.0-rc3 hardware test:** The native build and host tests passed. USB enumeration, SuperSpeed negotiation, transfer speeds and SD-card behavior are still unverified on Switch 2.

## Features

- Automatic USB MTP connection on launch.
- Bidirectional file transfers between your computer and SD card.
- USB SuperSpeed support and asynchronous transfer buffering.
- Large-file handling and protected system paths.
- Glass-style graphical dashboard with connection status, transfer progress and speed, storage capacity, and recent activity.
- Crisp scalable type. The dashboard requests the console’s current display resolution and shows the actual render size in the footer. A docked 4K setup can use a 3840 × 2160 surface when supported; the app falls back if the higher resolution cannot be presented.
- Screen-off mode for long transfers, with A to wake.
- Console fallback and safe shutdown.

These are development features, not a hardware-verified release.

## Requirements

- Nintendo Switch 2 with a compatible homebrew environment.
- microSD Express card.
- USB data cable (SuperSpeed-capable recommended).
- Windows File Explorer or a compatible Linux MTP file manager, such as KDE Dolphin on SteamOS.

Final supported homebrew and operating system versions will be confirmed before release.

## Installation

Use the private hardware-test ZIP:

1. Extract `NS2xUSBDirect.nro` from the test ZIP.
2. Copy it to `sdmc:/switch/NS2xUSBDirect/NS2xUSBDirect.nro`.
3. Open your homebrew launcher and select NS2xUSBDirect.

## How to use

1. Launch NS2xUSBDirect and connect your Switch 2 to your computer using a USB data cable plugged into the console's bottom USB-C port first. Top-port compatibility is not verified.
2. Open the MTP portable device in your computer's file manager.
3. Copy files and folders in either direction.
4. Wait for transfers to finish before pressing **+** to exit or disconnecting the cable.

For long transfers, press **A** to turn off the handheld backlight where supported (otherwise the app shows a black screen), then press **A** again to show transfer progress. This is display-only, not system sleep. Leave NS2xUSBDirect open and don't press the console's POWER button during a transfer.

MTP appears as a portable device, not a drive letter. No NAND access or title installation is provided. Existing files are not replaced by ordinary uploads; use a different name. The app does allow explicit file moves, renames and deletion outside protected locations, so use a disposable folder for the first test. Avoid writing to the card from another app during a transfer.

## Hardware test

1. Use a known USB data cable. Open the device in Windows File Explorer or KDE Dolphin and create a disposable test folder.
2. Copy one file from the computer to the Switch and back. Compare the size or SHA-256, then start one large copy. Press **A** halfway through, check the copy keeps advancing on your computer, then press **A** again and verify the completed file. Note the link speed.
3. Cancel a copy before completion and reconnect. Verify that no incomplete file appeared under its final name, then complete a fresh copy. Test only with disposable files.

We will tag a stable release after real hardware passes. Steam Machine runner registration has not been verified for this repository.

## Credits and licensing

Built on [OunceMTP](https://github.com/venustrikes/ouncemtp), with its [ISC license and attribution](licenses/OunceMTP-ISC.txt) preserved. Developed using [ounce-devkit](https://github.com/ouncebrew/ounce-devkit).

The dashboard’s glyph atlas is derived from [Open Sans](licenses/OpenSans-Apache-2.0.txt).

See [upstream audit](docs/upstream.md) and [MTP integration notes](docs/mtp-import.md) for technical details.

---

Unofficial homebrew project. Not affiliated with or endorsed by Nintendo.
