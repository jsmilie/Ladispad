#!/bin/sh
# Builds and runs the tests with the PC's own gcc. In QMK MSYS: sh tests/run.sh
set -e
cd "$(dirname "$0")"
out="${TMPDIR:-/tmp}/ladispad_screen_test"
gcc -std=gnu11 -Wall -Wextra -Werror -I. -DQMK_KEYBOARD_H='"fake_qmk.h"' -o "$out" screen_test.c ../keymaps/vial/screen.c
"$out"

out="${TMPDIR:-/tmp}/ladispad_reset_keys_test"
gcc -std=gnu11 -Wall -Wextra -Werror -I. -DQMK_KEYBOARD_H='"fake_qmk.h"' -o "$out" reset_keys_test.c ../keymaps/vial/reset_keys.c
"$out"
