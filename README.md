<p align="center">
  <img src="./CBC0A9B0-FD4D-45F2-B2A5-88C760B9AAC3.png" alt="NS2xUSBDirect logo" width="200">
</p>

# NS2xUSBDirect

Copy files between your computer and your Nintendo Switch 2 microSD Express card over USB. NS2xUSBDirect runs in kaiHEN and exposes the SD card as an **SD-only** MTP portable device. No Wi-Fi or FTP is needed.

> **Hardware-test candidate: v0.4.0-rc3.** The **bottom USB-C port** worked in a Switch 2 test; the top port did not and is not supported for transfers. Docked 4K, physical transfer speeds, and uninterrupted transfers with the screen off are unverified on hardware.

[Release notes and test build](docs/releases/v0.4.0-rc3.md) · [Hardware checklist](docs/release-checklist.md)

## Dashboard preview

![NS2xUSBDirect dashboard preview](./preview.jpg)

## Quick start

1. Extract the test ZIP and copy its `switch` folder to the root of your SD card. The app belongs at `/switch/NS2xUSBDirect/NS2xUSBDirect.nro`.
2. Launch **NS2xUSBDirect** in kaiHEN. With the console undocked, plug a USB **data** cable directly into the **bottom USB-C port** and into your computer.
3. Open **Nintendo Switch 2** in your computer's MTP-capable file manager. Try Windows File Explorer or KDE Dolphin on SteamOS with MTP support. It appears as a portable device, not a drive letter.
4. Copy files in either direction. Wait for the transfer to finish before unplugging or pressing **+** to exit.

## Controls

| Button | Action |
| --- | --- |
| **A** | Blank or wake the display. This is not system sleep; keep the app open and do not press POWER mid-copy. |
| **X** | Switch between the quick guide and recent activity. |
| **+** | Exit when no transfer is active. |

The dashboard shows progress, transfer rate, negotiated USB link, and available SD space. Its footer reports the actual render size, not the TV's output resolution.

## File safety

Ordinary uploads do not overwrite existing files. The app can still explicitly rename, move, or delete ordinary SD files, so use a disposable folder for your first test. System paths are protected; the app does not access NAND or install titles. Do not write to the SD card from another app while USB transfers are active.

## Credits

Built on [OunceMTP](https://github.com/venustrikes/ouncemtp) ([ISC notice](licenses/OunceMTP-ISC.txt)), using [ounce-devkit](https://github.com/ouncebrew/ounce-devkit). The dashboard font atlas is derived from [Open Sans](licenses/OpenSans-Apache-2.0.txt).

[Build and renderer notes](docs/dashboard.md) · [Upstream attribution](docs/mtp-import.md)

Unofficial homebrew. Not affiliated with or endorsed by Nintendo.

## License

NS2xUSBDirect is distributed under the [ISC License](LICENSE). Third-party components retain their respective licenses and notices, including [OunceMTP](licenses/OunceMTP-ISC.txt) and [Open Sans](licenses/OpenSans-Apache-2.0.txt).

## Support development

NS2xUSBDirect is free. If you enjoy the project and would like to support future development, you can optionally buy me a coffee.

[![Buy me a coffee on Ko-fi](https://img.shields.io/badge/Ko--fi-Buy%20me%20a%20coffee-FF5E5B?logo=ko-fi&logoColor=white)](https://ko-fi.com/blueshockz47)
