"""Exercise the display state machine with fake backlight and renderer."""
import pathlib
import subprocess
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]


class ScreenOffTests(unittest.TestCase):
    def test_display_lifecycle(self):
        harness = r"""
#include <assert.h>
#include "screen_off.h"
static int off_calls, on_calls, blank_calls;
static bool off_ok = true, on_ok = true, blank_ok = true;
static bool backlight(bool off) {
    if (off) { ++off_calls; return off_ok; }
    ++on_calls; return on_ok;
}
static bool blank(void) { ++blank_calls; return blank_ok; }
int main(void) {
    screen_mode_t mode = SCREEN_VISIBLE;
    screen_ops_t ops = {backlight, blank};
    assert(!screen_step(&mode, ops, false, true, true, true));
    assert(!screen_step(&mode, ops, true, false, true, true));
    assert(screen_step(&mode, ops, true, true, false, true));
    assert(mode == SCREEN_VISIBLE && off_calls == 0 && blank_calls == 0);

    assert(screen_step(&mode, ops, true, true, true, true));
    assert(mode == SCREEN_BACKLIGHT_OFF && off_calls == 1 && blank_calls == 0);
    for (int i = 0; i < 120; ++i)
        assert(screen_step(&mode, ops, false, true, true, true));
    assert(mode == SCREEN_BACKLIGHT_OFF && off_calls == 1 && on_calls == 0);
    assert(screen_step(&mode, ops, true, true, true, true));
    assert(mode == SCREEN_VISIBLE && on_calls == 1);

    off_ok = false;
    assert(screen_step(&mode, ops, true, true, true, true));
    assert(mode == SCREEN_BLANKED && blank_calls == 1);
    assert(screen_step(&mode, ops, true, true, true, true));
    assert(mode == SCREEN_VISIBLE && on_calls == 1);
    assert(screen_step(&mode, ops, true, true, true, false));
    assert(mode == SCREEN_BLANKED && off_calls == 2 && blank_calls == 2);
    assert(screen_step(&mode, ops, false, false, true, false));
    assert(mode == SCREEN_VISIBLE);

    blank_ok = false;
    assert(screen_step(&mode, ops, true, true, true, false));
    assert(mode == SCREEN_VISIBLE);

    off_ok = true;
    assert(screen_step(&mode, ops, true, true, true, true));
    on_ok = false;
    assert(screen_step(&mode, ops, true, true, true, true));
    assert(mode == SCREEN_RESTORING);
    on_ok = true;
    assert(screen_step(&mode, ops, false, true, true, true));
    assert(mode == SCREEN_VISIBLE && on_calls == 3);

    assert(screen_step(&mode, ops, true, true, true, true));
    assert(screen_step(&mode, ops, false, true, true, false));
    assert(mode == SCREEN_VISIBLE && on_calls == 4);
    assert(screen_step(&mode, ops, true, true, true, true));
    screen_restore(&mode, ops);
    assert(mode == SCREEN_VISIBLE && on_calls == 5);
    screen_restore(&mode, ops);
    assert(on_calls == 5);
}
"""
        with tempfile.TemporaryDirectory() as tmp:
            src = pathlib.Path(tmp) / "harness.c"
            exe = pathlib.Path(tmp) / "harness"
            src.write_text(harness)
            subprocess.run(
                ["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                 "-I", ROOT / "source", src, ROOT / "source/screen_off.c",
                 "-o", exe], check=True,
            )
            subprocess.run([exe], check=True)
