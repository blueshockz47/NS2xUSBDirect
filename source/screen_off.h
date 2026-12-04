/* App-local display state. Does not own or control the MTP worker. SPDX-License-Identifier: ISC */
#pragma once
#include <stdbool.h>

typedef enum {
    SCREEN_VISIBLE, SCREEN_BACKLIGHT_OFF, SCREEN_BLANKED, SCREEN_RESTORING
} screen_mode_t;

typedef struct {
    bool (*backlight)(bool off);
    bool (*blank)(void);
} screen_ops_t;

/* True means the input was consumed. Even a failed toggle must not act as Exit. */
bool screen_step(screen_mode_t *mode, screen_ops_t ops, bool press,
                 bool foreground, bool ready, bool handheld);
void screen_restore(screen_mode_t *mode, screen_ops_t ops);
