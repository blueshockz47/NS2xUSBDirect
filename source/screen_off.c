/* SPDX-License-Identifier: ISC */
#include "screen_off.h"

void screen_restore(screen_mode_t *mode, screen_ops_t ops)
{
    if (*mode == SCREEN_BACKLIGHT_OFF || *mode == SCREEN_RESTORING)
        *mode = ops.backlight(false) ? SCREEN_VISIBLE : SCREEN_RESTORING;
    else
        *mode = SCREEN_VISIBLE;
}

bool screen_step(screen_mode_t *mode, screen_ops_t ops, bool press,
                 bool foreground, bool ready, bool handheld)
{
    if (*mode == SCREEN_RESTORING) {
        screen_restore(mode, ops);
        return true;
    }
    if (*mode != SCREEN_VISIBLE) {
        if (press || !foreground || (*mode == SCREEN_BACKLIGHT_OFF && !handheld))
            screen_restore(mode, ops);
        return true;
    }
    if (!foreground || !press) return false;
    if (ready) {
        if (handheld && ops.backlight(true)) *mode = SCREEN_BACKLIGHT_OFF;
        else if (ops.blank()) *mode = SCREEN_BLANKED;
    }
    return true;
}
