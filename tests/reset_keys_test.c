/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Runs keymaps/vial/reset_keys.c on a PC with every combination of held keys. */
#include <stdio.h>
#include "fake_qmk.h"

static matrix_row_t held, seen;
static int          scans, waited, resets;

uint8_t      matrix_scan(void) { scans++; if (scans > 1 && waited >= 5) seen = held; return 0; }
matrix_row_t matrix_get_row(uint8_t row) { return row == 0 ? seen : 0; }
void         wait_ms(uint32_t ms) { waited += ms; }
void         eeconfig_disable(void) { resets++; }

void bootmagic_lite(void);

int main(void) {
    int failures = 0, reset_total = 0;
    for (int keys = 0; keys < 1 << MATRIX_COLS; keys++) {
        held = keys; seen = 0; scans = waited = resets = 0;
        bootmagic_lite();
        int expected = (keys & 1) && (keys & 64);
        if (resets != expected) { failures++; printf("FAIL keys %03x: %d resets\n", keys, resets); }
        reset_total += resets;
    }
    if (reset_total != 512) failures++;
    printf(failures ? "%d reset key check(s) failed\n" : "all reset key checks passed\n", failures);
    return failures != 0;
}