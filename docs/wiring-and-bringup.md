# ESP32 + MPU6050 wiring and bench bring-up

## Baseline pin map

The initial firmware targets a classic ESP32 DevKit-style board with GPIO 21 as SDA and GPIO 22 as SCL.

| Signal | ESP32 pin | Notes |
|---|---:|---|
| 3.3 V | 3V3 | Check the breakout board's supply specification |
| Ground | GND | Common ground |
| I2C data | GPIO 21 | SDA |
| I2C clock | GPIO 22 | SCL |
| Address select | GND | AD0 low gives address 0x68 |

Use 3.3 V logic. Do not assume every MPU6050 breakout has the same regulator or pull-up arrangement. Check the board markings and documentation before applying power.

## Bring-up checklist

- [ ] Confirm the exact ESP32 board variant and pinout.
- [ ] Inspect the MPU6050 breakout labels and supply requirements.
- [ ] Connect power and I2C only; leave all motors disconnected.
- [ ] Upload `firmware/esp32_mpu6050/esp32_mpu6050.ino`.
- [ ] Confirm the sketch reports the expected MPU6050 identity.
- [ ] Keep the sensor still through gyro calibration.
- [ ] Check that roll/pitch are reasonably stable while stationary.
- [ ] Tilt around one axis at a time and confirm the sign and axis mapping.
- [ ] Save a short serial log with board, sensor, firmware revision, and test conditions.

## What counts as a successful first test?

A successful test means the sensor is detected consistently, startup calibration completes, and telemetry is produced without repeated I2C errors. It does not demonstrate accurate absolute attitude, yaw observability, reaction-wheel control, or spacecraft performance.

## Next engineering steps

1. Characterise gyro bias and noise over repeated stationary runs.
2. Document the sensor-to-body coordinate frame and axis mapping.
3. Add a timestamped log capture and offline plotting script.
4. Validate the filter against known static tilt angles.
5. Only after sensor validation, design a separately powered and guarded motor-driver test.
