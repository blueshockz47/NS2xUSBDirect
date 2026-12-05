<p align="center">
  <img src="./CBC0A9B0-FD4D-45F2-B2A5-88C760B9AAC3.png" alt="NS2xUSBDirect logo" width="200">
</p>

# NS2xUSBDirect

Copy files between your computer and your Nintendo Switch 2 microSD Express card over USB. NS2xUSBDirect runs in kaiHEN and exposes the SD card as an **SD-only** MTP portable device. No Wi-Fi, FTP, or companion PC app is needed.

[**Download v0.5.0-RC1 (ZIP)**](https://github.com/blueshockz47/NS2xUSBDirect/releases/download/v0.5.0-RC1/NS2xUSBDirect-v0.5.0-RC1.zip) · [Release notes](https://github.com/blueshockz47/NS2xUSBDirect/releases/tag/v0.5.0-RC1) · [Matching source](https://github.com/blueshockz47/NS2xUSBDirect/releases/download/v0.5.0-RC1/NS2xUSBDirect-v0.5.0-RC1-SOURCE.zip) · [Checksums](https://github.com/blueshockz47/NS2xUSBDirect/releases/download/v0.5.0-RC1/SHA256SUMS.txt)

## What’s new in v0.5.0-RC1

- **Faster SuperSpeed uploads.** The Lab E5 build, which RC1 uses for its transfer settings, completed a **76.37 GiB** PC-to-Switch copy at **107.2 MiB/s** in **12 min 10 sec** on one Switch 2 setup. Your speed will depend on the USB connection and microSD card. USB 2 High-Speed retains the previous transfer settings.
- **Automatic USB recovery.** If an interrupted upload stalls, the app reconnects USB. Wait for **Nintendo Switch 2** to reappear under **This PC**, then reopen **SD Card** in the same Explorer window. No cable pull is needed. Interrupted transfers do not resume.
- **Live progress and completed speed.** When the computer supplies the file size, the Switch shows progress and ETA. After an upload, press **X** and look for the **Complete** rate in Recent activity.

Use the **bottom USB-C port** on the Switch 2 and a SuperSpeed data cable connected directly to the PC. The dashboard shows whether the connection negotiated SuperSpeed.

For the exact release source, use **Matching source** above rather than GitHub’s automatically generated source archive.

## Dashboard preview

![NS2xUSBDirect dashboard preview](./preview.jpg)

## Quick start

1. Extract the install ZIP and copy its `switch` folder to the root of your SD card. The app belongs at `/switch/NS2xUSBDirect/NS2xUSBDirect.nro`.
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

Built on [OunceMTP](https://github.com/venustrikes/ouncemtp) ([ISC notice](licenses/OunceMTP-ISC.txt)), with SuperSpeed USB setup adapted from [Kai-MTP](https://github.com/Sank-kab/Kai-MTP/tree/v3.0.0), using [ounce-devkit](https://github.com/ouncebrew/ounce-devkit). The dashboard font atlas is derived from [Open Sans](licenses/OpenSans-Apache-2.0.txt).

[Build and renderer notes](docs/dashboard.md) · [Upstream attribution](docs/mtp-import.md)

Unofficial homebrew. Not affiliated with or endorsed by Nintendo.

## License

NS2xUSBDirect is distributed under the [ISC License](LICENSE). Third-party components retain their respective licenses and notices, including [OunceMTP](licenses/OunceMTP-ISC.txt) and [Open Sans](licenses/OpenSans-Apache-2.0.txt).

## Support development

NS2xUSBDirect is free. If you enjoy the project and would like to support future development, you can optionally buy me a coffee.

[![Buy me a coffee on Ko-fi](https://img.shields.io/badge/Ko--fi-Buy%20me%20a%20coffee-FF5E5B?logo=ko-fi&logoColor=white)](https://ko-fi.com/blueshockz47)
