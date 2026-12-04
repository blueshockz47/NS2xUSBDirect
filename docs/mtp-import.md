# OunceMTP attribution

Imported from https://github.com/venustrikes/ouncemtp at 46c3056251e21e3a39a92ddc9b9881b4df6ccc2a. ISC license in licenses/OunceMTP-ISC.txt; original source notices and UI credit retained.

Local changes include SD-only branding, protected root names, reserved staging names, non-overwriting staged uploads, an EGL dashboard, and host/native CI. The hardware-test candidate does not advertise the Android in-place edit extensions; partial reads remain supported. Explicit delete, move, and rename are still available for ordinary SD files.

Interrupted transfers discard their current staging file. A hard power loss can still leave a hidden staging file; the app deliberately does not delete pre-existing files at startup. Do not mount the SD card for writing from another app while transfers are active. Concurrent-writer behavior and physical USB speed are not verified.
