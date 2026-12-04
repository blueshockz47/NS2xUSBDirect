# Native build

NS2xUSBDirect uses libounce, the Switch 2 CPU flags, and OunceVK's EGL backend. The NRO contains a 256×256 launcher image converted from the project's original artwork.

Build with a provisioned Switch 2 SDK:

```sh
make DEVKITPRO=/opt/devkitpro
make -C tests
python3 -m unittest discover -s tests -v
```

The existing native GitHub Actions workflow builds the ounce-devkit source at revision `707bcc9f2ce4042bd34eff03b6d3f7eb2670aa2b` in an isolated container. Its artifact includes the toolchain package inventory and checksums. The v0.4.0-rc1 local build uses libounce 20261127-1 and OunceVK 20261123.1-1, matching the prior verified GitHub build's SDK package versions. The Steam Machine runner has not been verified for this repository.

The host suite uses anonymous pipes, tests 512- and 1024-byte USB packet models with 1 MiB and 4 MiB transfer buffers, and includes cancellation and destination safety checks. It does not certify physical USB enumeration, SS negotiation, cable behavior, or SD card durability. Keep the hardware checklist small and use a disposable folder.
