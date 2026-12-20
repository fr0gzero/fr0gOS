#!/bin/bash
# Run inside a clean Betaflight 2026.6.2 checkout with src/config initialized.
set -eu
root=$(cd "$(dirname "$0")/../.." && pwd)
p=$root/patches/history/fr0gOS-v1.3
test "$(git rev-parse HEAD)" = e0b7bb01b17b21351057e9ead2d1ab39dd44fa16
test "$(git -C src/config rev-parse HEAD)" = 3a406c5c30c20d7c3bc7dd5ed547cca961baf0a9
git diff --quiet && git diff --cached --quiet || { echo 'Use a clean checkout'; exit 1; }
git apply "${p}-r27_betaflight-2026.6.2.patch"
for step in r27_to_r28 r28_to_r29 r29_to_r30; do
    git apply "$p-$step.patch"
done
git apply "$root/patches/mk4-1-rolling.patch"
git diff --check
bash "$root/tools/rolling41/run.sh"
make -j4 CONFIG=BETAFPVG473_V2 EXTRA_FLAGS=-DUSE_FROG_ROLLING
