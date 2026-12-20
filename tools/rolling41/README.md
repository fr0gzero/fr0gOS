# MK4-1 rolling Blackbox · bench candidate

The experimental change is scoped to the Matrix 1S II (BETAFPVG473_V2) and the USE_FROG_ROLLING build flag. No board has been flashed. No automatic changes to arm logic, tuning or radio settings. The installed December build has no source revision. Compare features and configuration before considering a flash.

## Reproduce

From a separate clean Betaflight checkout at e0b7bb01b17b21351057e9ead2d1ab39dd44fa16 (2026.6.2), initialize src/config at the pinned submodule revision and install the Arm SDK with make arm_sdk_install. Use Linux, bash, gcc with ASan and UBSan, and Arm GCC 13.3. Run the following from the Betaflight root, adjusting the sibling path.

```sh
bash ../fr0gOS/tools/rolling41/prepare.sh
# Optional private replay with a 2 KiB aligned export of at least four logs
bash ../fr0gOS/tools/rolling41/run.sh /path/to/input.bbl /tmp/retained.bbl
```

The preparation script changes the clean checkout. It applies the cumulative r27 patch then the three incremental updates to r30. The top-level r30 patch alone failed on the clean base. The additional patch lives in patches/mk4-1-rolling.patch.

## Operation

Four 4 MiB slots on one 16 MiB SPI NOR partition. Each recording has 4,194,288 bytes after a 16-byte generation marker. Long sessions stop at that limit. At the recorded data rates this may be under two minutes. Every recording including brief arms consumes a slot. There is no permanent crash pin. After four recordings, the oldest is reclaimed while disarmed, leaving the latest three in chronological order and one free slot. Export important flights promptly.

Linear logs stay read-only. Verify an independent backup before a one-time explicit full Blackbox erase for migration. Do not downgrade over rolling data without exporting it and clearing the log partition. No periodic full chip erase. Sector cleanup runs back to front, marker last. A torn marker or invalid sequence locks automatic writes. Erase verification samples the first 16 bytes of each sector. Free-space probing assumes 2 KiB blocks with nonblank starts. Power loss during an actual chip operation still needs bench validation.

Check flash_info or Blackbox stats. READY means ready to log. WAIT means cleanup is pending. LOCK indicates an incompatible format or geometry. ERROR requires investigation. FULL means the current recording hit its slot limit. No new erase starts while armed. An already issued erase can complete. Arming during cleanup skips that recording, and maintenance resumes on disarm. Wait for READY. Never assume the OSD warning is visible on a particular layout.

## Tests and review for Claude and Codex

Clean ARM cross-build passed. The host harness compiles the patched FlashFS code with simulated flash, deferred writes and busy time. Rotation, reboot during cleanup, abrupt recording interruption, torn marker, oversized write, wrong geometry, legacy data, failed erase and armed pause passed. Replayed eight private recordings (largest 3,307,520 bytes). Retained bytes matched after every reboot. The decoder recognized the last three as 43.467, 63.739 and 40.936 seconds. The original final recording was truncated. No personal flight files are included.

Open review items before hardware rollout

1. Verify the installed custom source and restore path, full settings and known-good firmware backup. Test only on a props-off bench with cooling. Validate real SPI timing, DMA completion, OSD, mode transitions, and the no-log behavior during cleanup.
2. Check chip erase, slot wrap, repeated short arms, interruption during the final sector erase, immediate rearm, MSP compressed and uncompressed downloads and USB mass storage. Check downloaded logs in Explorer. The host test does not exercise the physical driver, scheduler or those transports.
3. Measure time to READY and longest flight at current sample rate. Consider variable space allocation if a full flight exceeds a slot. Recheck other boards' flash geometry independently. No fleet builds until MK4-1 passes.
