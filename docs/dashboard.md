# Dashboard renderer

The graphical mode uses a resolution-independent 1280 × 720 layout. It asks libounce for the current handheld or docked buffer size, then uses the actual EGL surface size for the viewport. The footer reports that size, not the TV's signal resolution. If the requested surface cannot be created or presented, the renderer retries at the prior fixed size; the text-console fallback remains available.

Frosted panels use rounded signed-distance shapes with an edge highlight and a procedural backdrop. The renderer does not capture or blur other apps. Text uses an embedded, antialiased Open Sans Semibold distance-field atlas, with measured truncation for long file names. It supports ASCII and the Latin-1 range; unsupported glyphs in filenames appear as a question mark in the dashboard only. Filenames on SD are not changed.

## Offscreen check

From the repository root with a prebuilt atlas (`make build/glass-font.rle`), a host with Mesa EGL and GLES can exercise the same renderer:

```sh
cc -std=gnu11 -O2 -Wall -Wextra -Werror -I source \
  -I "$DEVKITPRO/portlibs/switch2/include" \
  tools/dashboard-preview.c source/dashboard.c source/font_blob.S \
  -l:libEGL.so.1 -l:libGLESv2.so.2 -lm -o /tmp/ns2usb-preview
EGL_PLATFORM=surfaceless LIBGL_ALWAYS_SOFTWARE=1 \
  /tmp/ns2usb-preview 3840 0 /tmp/ns2usb-4k.ppm
```

Preview widths: 1280, 1920 and 3840. Scenarios: 0 transfer, 1 no cable, 2 error, 3 activity. Each run also checks a black frame and redraw. This is a renderer smoke test, not a Switch 2 hardware result or a USB speed benchmark. To regenerate the atlas, use `tools/make-glass-font.py` with the Open Sans Semibold font identified by the checksum in `assets/glass-font.h`; the build does not require the generator's Python dependencies.
