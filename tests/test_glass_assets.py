"""Check the embedded atlas can be decoded and that glyphs stay in bounds."""
import base64
from pathlib import Path
import re
import unittest

ASSETS = Path(__file__).resolve().parents[1] / "assets"


class GlassAtlasTests(unittest.TestCase):
    def test_packed_atlas_and_glyph_bounds(self):
        meta = (ASSETS / "glass-font.h").read_text()
        width, height = (int(re.search(rf"#define FONT_{axis} (\d+)", meta)[1])
                         for axis in ("W", "H"))
        raw = base64.b64decode(b"".join((ASSETS / "glass-font.rle.b64").read_bytes().split()),
                              validate=True)
        off = 0
        atlas = bytearray()
        while off < len(raw):
            cmd = raw[off]
            n = (cmd & 127) + 1
            take = 1 if cmd >= 128 else n
            off += 1
            self.assertLessEqual(off + take, len(raw))
            chunk = raw[off:off + take]
            atlas.extend(chunk * n if cmd >= 128 else chunk)
            off += take
            self.assertLessEqual(len(atlas), width * height)
        self.assertEqual(len(atlas), width * height)
        glyphs = [list(map(int, row.split(",")))
                  for row in re.findall(r"^    \{([0-9,\-]+)\},$", meta, flags=re.M)]
        self.assertEqual([g[0] for g in glyphs],
                         [*range(32, 127), *range(160, 256), 0x2026])
        for cp, x, y, w, h, dx, dy, advance in glyphs:
            self.assertGreaterEqual(advance, 0)
            self.assertLess(x + w, width)
            self.assertLess(y + h, height)
            if w and h:
                self.assertGreater(max(max(atlas[(y+i)*width+x:(y+i)*width+x+w])
                                       for i in range(h)), 128, f"glyph {cp}")
