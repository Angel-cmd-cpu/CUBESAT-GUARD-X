# ESP32 + MPU6050 sensor bring-up

## Purpose

This first firmware milestone verifies I2C communication, configures the MPU6050, estimates stationary gyro bias, and streams basic IMU telemetry. It deliberately does not enable or command any reaction-wheel motor.

## Hardware baseline

- Classic ESP32 DevKit-style board (not ESP32-S2/S3 pin assumptions)
- MPU6050 breakout, commonly sold as GY-521
- Jumper wires and USB cable

## Wiring

| MPU6050 | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| AD0 | GND (selects I2C address 0x68) |

Use 3.3 V logic. Confirm the pin labels and power requirements of your specific breakout before connecting it. If your board uses different I2C pins, change `SDA_PIN` and `SCL_PIN` in the sketch. Some ESP32 variants use different default pins.

## Upload

1. Install the Espressif ESP32 board package in Arduino IDE.
2. Select the exact ESP32 board variant and its serial port.
3. Open `esp32_mpu6050.ino`.
4. Upload, then open Serial Monitor at **115200 baud**.
5. Keep the sensor still during the startup gyro calibration.
6. Tilt the board slowly and inspect roll/pitch telemetry.

## Expected output

The sketch prints a CSV header followed by timestamp, estimated roll/pitch, integrated gyro-only yaw, gyro rates, and acceleration in g.

## Interpretation and limitations

- Roll and pitch use a simple complementary filter blending gyro integration with accelerometer tilt.
- Accelerometer tilt is only a useful gravity reference when linear acceleration is modest.
- Yaw is integrated from the Z gyro only. The MPU6050 has no magnetometer, so yaw will drift and is not an absolute heading estimate.
- The sketch assumes a particular sensor mounting orientation; remap axes and signs for the final mechanical installation.
- Startup gyro calibration assumes the sensor is stationary. Temperature changes and bias drift are not compensated.
- This is sensor bring-up firmware, not a complete attitude estimator or flight controller.

## Safety

No motor driver or reaction wheel should be connected to this first test. Secure wiring, avoid short circuits, and do not power motors from the ESP32 3.3 V pin. Motor power and control will be designed and tested as a separate milestone.
