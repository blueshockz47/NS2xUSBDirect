# Native build audit

OunceMTP upstream https://github.com/venustrikes/ouncemtp at 46c3056251e21e3a39a92ddc9b9881b4df6ccc2a has an ISC LICENSE and Switch 2 Makefile. KaiDump source/mtp/README.md identifies that exact revision. Its transport uses usb:ds, async endpoint operations and optional SuperSpeed descriptors; its responder implements SendObject, GetObject and DeleteObject with two 1 MiB buffers. Prefer standalone upstream for Batch B. No code imported yet. Verify individual notices and protect SD paths before enabling writes.

CI candidate ounce-devkit source revision 707bcc9f2ce4042bd34eff03b6d3f7eb2670aa2b. Docker build isolates SDK from existing CI host. Package versions are recorded at build time; Docker base and package contents are not yet immutable. Existing Steam Machine SDK identity remains unverified. Probe is not an MTP server and does not open USB services.
