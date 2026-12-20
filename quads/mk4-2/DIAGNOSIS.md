# MK4-2 diagnosis · grounded

Mobula6 Race HD, original AIO5, target CRAZYBEEF4SX1280, custom Betaflight 2026.6.2. Keep disconnected pending board inspection. No settings were changed during diagnosis.

- USB recheck identified the same MCU. SPI ExpressLRS enabled, pairing UID empty, RX rate zero, RXLOSS. All twenty AUX ranges are empty and stick arming is off. There is no configured arming input.
- Current roll and yaw alignment are both zero. Both November profiles specify 180 and 225 degrees respectively. Motor pin order and output permutation differ as well. Compare quads/mk4-2/fr0gOS_cli_v1.3r23.txt and the pre-fr0gOS diff. Do not blindly apply either file or enable arming.
- Earlier stationary test had 82 X deviations over 100 counts from the run median in 1,200 samples. A separate 250-sample test showed 28 X deviations, zero on Y or Z. Calibration cleared on one boot, then CALIB returned at 83 seconds uptime on another. The latter reported 71 C MCU temperature on USB. This measures the MCU, not a specific failed component.
- Suspect intermittent sensor, supply or bus fault. Cause remains unproven. Avoid bypassing calibration. Inspect board, connectors and contamination with power removed. Bench isolation with proper instruments or a known-good AIO is the next hardware step. Verify board orientation, sensor stability, RX, failsafe and actual motor positions before any flight. MK4-1 uses serial ELRS and its recovery procedure does not establish a fix for this SPI board.
