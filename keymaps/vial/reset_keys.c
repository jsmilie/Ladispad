/* SPDX-License-Identifier: GPL-2.0-or-later */
#include QMK_KEYBOARD_H

/* Keys 1 and 7, the top and bottom key of the left column. */
#define RESET_KEYS (((matrix_row_t)1 << 0) | ((matrix_row_t)1 << 6))

/* Replaces QMK's own check, which resets the layout when Key 1 alone is held while the pad gets power. */
void bootmagic_lite(void) {
    /* The second scan is needed because the first one only starts the debounce time. */
    matrix_scan();
    wait_ms(30);
    matrix_scan();
    if ((matrix_get_row(0) & RESET_KEYS) == RESET_KEYS) eeconfig_disable();
}