#!/bin/bash
set -eu
dir=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for h in platform.h build/debug.h common/maths.h common/printf.h drivers/flash/flash.h drivers/light_led.h drivers/time.h fc/runtime_config.h; do
    mkdir -p "$tmp/$(dirname "$h")"
    touch "$tmp/$h"
done
gcc -std=gnu11 -O1 -Wall -Wextra -Werror -fsanitize=undefined,address -no-pie -I"$tmp" -Isrc/main "$dir/test_flash.c" -o "$tmp/test"
"$tmp/test" "$@"
