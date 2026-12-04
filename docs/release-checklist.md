# Release checklist

## Prepare the prerelease draft

1. Create a draft targeting the tested code revision `1e54611f5c93adca5c2f02ecfe6f6bbd3cabdfb4`, with tag `v0.4.0-rc3`, title **NS2xUSBDirect v0.4.0-rc3**, and **Set as a pre-release** selected. Do not use a newer code commit unless it has been built and tested.
2. Copy the [v0.4.0-rc3 release notes](releases/v0.4.0-rc3.md) into the draft and attach the packaged `NS2xUSBDirect-v0.4.0-rc3.zip`, not only the raw NRO. The ZIP keeps the installation layout and third-party notices together.
3. Verify the downloadable ZIP, its included checksum manifest, and the tested revision. Keep the existing repository visibility unless the owner explicitly changes it.

Before making the repository or binaries public, confirm distribution rights for the project code, launcher artwork, and linked dependencies. Keep the existing OunceMTP and Open Sans notices with the release.

## Hardware checks before Stable

- [x] Bottom USB-C worked in a console test; top USB-C did not. Document as bottom-port only.
- [ ] Bottom USB-C: copy a disposable file to the Switch and back. Compare SHA-256 and note the link speed shown on the dashboard.
- [ ] Start a large copy. Press **A**, confirm the PC's copy keeps advancing, then press **A** again and verify the completed file.
- [ ] Cancel a disposable upload, reconnect, and confirm no incomplete file appeared under its final name.
- [ ] If claiming docked 4K support, verify a 4K framebuffer on the console using the footer and record any limitations. Otherwise list docked 4K as unverified.

Publish as a prerelease, not Stable, until the relevant hardware checks pass.
