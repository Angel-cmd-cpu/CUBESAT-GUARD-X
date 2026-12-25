/*
 * CUBESAT-GUARD X — ESP32 + MPU6050 sensor bring-up
 *
 * Board: classic ESP32 DevKit-style board (adjust pins if needed)
 * Sensor: MPU6050 at I2C address 0x68 (AD0 low)
 * Arduino IDE: ESP32 board package; no third-party library required.
 *
 * This firmware reads the IMU, estimates roll/pitch with a complementary
 * filter, integrates gyro Z for a drift-prone yaw demonstration, and emits
 * CSV telemetry. It does NOT drive motors or reaction wheels.
 *
 * Keep the board stationary during startup gyro calibration.
 */

#include <Arduino.h>
#include <Wire.h>
#include <math.h>

constexpr uint8_t MPU_ADDR = 0x68;
constexpr int SDA_PIN = 21;
constexpr int SCL_PIN = 22;
constexpr uint32_t SAMPLE_PERIOD_US = 10000; // 100 Hz
constexpr uint16_t CALIBRATION_SAMPLES = 1500;
constexpr float GYRO_LSB_PER_DPS = 131.0f;   // +/-250 deg/s
constexpr float ACCEL_LSB_PER_G = 16384.0f;  // +/-2 g
constexpr float FILTER_ALPHA = 0.98f;

struct ImuRaw {
  int16_t ax, ay, az;
  int16_t temperature;
  int16_t gx, gy, gz;
};

float gyroOffsetX = 0.0f;
float gyroOffsetY = 0.0f;
float gyroOffsetZ = 0.0f;

float rollDeg = 0.0f;
float pitchDeg = 0.0f;
float yawGyroDeg = 0.0f;
bool filterInitialised = false;

bool writeRegister(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

bool readRaw(ImuRaw &raw) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B); // ACCEL_XOUT_H, contiguous 14-byte sensor block
  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  const uint8_t received = Wire.requestFrom(MPU_ADDR, (uint8_t)14, (uint8_t)true);
  if (received != 14) {
    while (Wire.available()) Wire.read();
    return false;
  }

  raw.ax = (int16_t)((Wire.read() << 8) | Wire.read());
  raw.ay = (int16_t)((Wire.read() << 8) | Wire.read());
  raw.az = (int16_t)((Wire.read() << 8) | Wire.read());
  raw.temperature = (int16_t)((Wire.read() << 8) | Wire.read());
  raw.gx = (int16_t)((Wire.read() << 8) | Wire.read());
  raw.gy = (int16_t)((Wire.read() << 8) | Wire.read());
  raw.gz = (int16_t)((Wire.read() << 8) | Wire.read());
  return true;
}

bool initialiseMpu() {
  // Wake device; select +/-250 deg/s gyro and +/-2 g accelerometer ranges.
  if (!writeRegister(0x6B, 0x00)) return false;
  delay(100);
  if (!writeRegister(0x1B, 0x00)) return false;
  if (!writeRegister(0x1C, 0x00)) return false;
  // Enable a modest digital low-pass filter (register value 0x03).
  if (!writeRegister(0x1A, 0x03)) return false;
  return true;
}

bool calibrateGyro() {
  Serial.println("# Keep the IMU completely still: calibrating gyro bias...");
  double sumX = 0.0, sumY = 0.0, sumZ = 0.0;

  for (uint16_t i = 0; i < CALIBRATION_SAMPLES; ++i) {
    ImuRaw raw;
    if (!readRaw(raw)) return false;
    sumX += raw.gx;
    sumY += raw.gy;
    sumZ += raw.gz;
    delay(3);
  }

  gyroOffsetX = sumX / CALIBRATION_SAMPLES;
  gyroOffsetY = sumY / CALIBRATION_SAMPLES;
  gyroOffsetZ = sumZ / CALIBRATION_SAMPLES;
  Serial.println("# Gyro calibration complete.");
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(400000);

  // Check WHO_AM_I (MPU6050 normally returns 0x68).
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x75);
  if (Wire.endTransmission(false) != 0 ||
      Wire.requestFrom(MPU_ADDR, (uint8_t)1, (uint8_t)true) != 1) {
    Serial.println("# ERROR: MPU6050 not found at 0x68. Check wiring/address.");
    while (true) delay(1000);
  }

  const uint8_t identity = Wire.read();
  if (identity != 0x68) {
    Serial.print("# ERROR: unexpected WHO_AM_I = 0x");
    Serial.println(identity, HEX);
    while (true) delay(1000);
  }

  if (!initialiseMpu()) {
    Serial.println("# ERROR: failed to configure MPU6050.");
    while (true) delay(1000);
  }

  if (!calibrateGyro()) {
    Serial.println("# ERROR: failed to read MPU6050 during calibration.");
    while (true) delay(1000);
  }

  ImuRaw raw;
  if (!readRaw(raw)) {
    Serial.println("# ERROR: initial sensor read failed.");
    while (true) delay(1000);
  }

  const float ax = raw.ax / ACCEL_LSB_PER_G;
  const float ay = raw.ay / ACCEL_LSB_PER_G;
  const float az = raw.az / ACCEL_LSB_PER_G;
  rollDeg = atan2f(ay, az) * 180.0f / PI;
  pitchDeg = atan2f(-ax, sqrtf(ay * ay + az * az)) * 180.0f / PI;
  filterInitialised = true;

  Serial.println("# CUBESAT-GUARD X sensor telemetry; no motor outputs enabled");
  Serial.println("time_ms,roll_deg,pitch_deg,yaw_gyro_deg,gx_dps,gy_dps,gz_dps,ax_g,ay_g,az_g");
}

void loop() {
  static uint32_t lastSampleUs = micros();
  static uint32_t startMs = millis();

  const uint32_t nowUs = micros();
  if ((uint32_t)(nowUs - lastSampleUs) < SAMPLE_PERIOD_US) {
    return;
  }

  const float dt = (nowUs - lastSampleUs) / 1000000.0f;
  lastSampleUs = nowUs;

  ImuRaw raw;
  if (!readRaw(raw)) {
    Serial.println("# WARN: I2C read failed; sample skipped");
    return;
  }

  const float ax = raw.ax / ACCEL_LSB_PER_G;
  const float ay = raw.ay / ACCEL_LSB_PER_G;
  const float az = raw.az / ACCEL_LSB_PER_G;

  const float gx = (raw.gx - gyroOffsetX) / GYRO_LSB_PER_DPS;
  const float gy = (raw.gy - gyroOffsetY) / GYRO_LSB_PER_DPS;
  const float gz = (raw.gz - gyroOffsetZ) / GYRO_LSB_PER_DPS;

  const float accelRoll = atan2f(ay, az) * 180.0f / PI;
  const float accelPitch = atan2f(-ax, sqrtf(ay * ay + az * az)) * 180.0f / PI;

  if (!filterInitialised) {
    rollDeg = accelRoll;
    pitchDeg = accelPitch;
    filterInitialised = true;
  } else {
    rollDeg = FILTER_ALPHA * (rollDeg + gx * dt)
            + (1.0f - FILTER_ALPHA) * accelRoll;
    pitchDeg = FILTER_ALPHA * (pitchDeg + gy * dt)
             + (1.0f - FILTER_ALPHA) * accelPitch;
  }

  // MPU6050 has no magnetometer: yaw is gyro-only and will drift.
  yawGyroDeg += gz * dt;

  Serial.print(millis() - startMs);
  Serial.print(',');
  Serial.print(rollDeg, 3);
  Serial.print(',');
  Serial.print(pitchDeg, 3);
  Serial.print(',');
  Serial.print(yawGyroDeg, 3);
  Serial.print(',');
  Serial.print(gx, 3);
  Serial.print(',');
  Serial.print(gy, 3);
  Serial.print(',');
  Serial.print(gz, 3);
  Serial.print(',');
  Serial.print(ax, 4);
  Serial.print(',');
  Serial.print(ay, 4);
  Serial.print(',');
  Serial.println(az, 4);
}
