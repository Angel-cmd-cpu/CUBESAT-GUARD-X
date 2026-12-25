# System Architecture

## Purpose

This document describes the proposed architecture for the CUBESAT-GUARD X educational attitude-control demonstrator. It is a design baseline and does not claim that the full system has been built or tested.

## Functional data flow

```text
IMU sensors
    |
    v
Sensor acquisition and timestamping
    |
    v
Filtering / attitude estimation
    |
    v
Attitude and angular-rate error
    |
    v
Control law (initially PID/PD prototypes)
    |
    v
Wheel torque allocation
    |
    v
Motor drivers -> reaction wheels
    |
    +----> wheel speed / current feedback
    |
    v
Telemetry and fault monitoring
```

## Proposed subsystems

### 1. On-board controller

An ESP32-family microcontroller is the current candidate for the educational prototype. The final board selection must consider available timers, I2C/SPI interfaces, PWM capability, memory, power consumption, and real-time scheduling needs.

### 2. Inertial sensing

A six-axis IMU can provide three-axis angular-rate and specific-force measurements. A magnetometer may be added if the selected sensor supports it and magnetic disturbances are considered. Accelerometers do not provide a reliable gravity reference during arbitrary translational acceleration, so attitude estimation must account for this limitation.

### 3. Attitude estimation

The planned estimator will combine gyroscope integration with suitable reference measurements. Candidate approaches include a complementary filter or a quaternion-based estimator. The final method, coordinate conventions, calibration procedure, and update rate must be documented before implementation.

### 4. Reaction-wheel actuation

The concept uses three independently driven wheels with approximately orthogonal spin axes. Motor drivers must support controlled torque or a sufficiently characterised speed/current interface. Wheel speed and momentum limits must be enforced; a reaction wheel cannot provide unlimited stored angular momentum.

### 5. Control and allocation

The controller will generate a desired body torque from attitude and angular-rate errors. A wheel-allocation layer will map that torque to wheel commands using the actual wheel-axis geometry. Saturation and momentum management will be addressed explicitly.

### 6. Telemetry and fault monitoring

Planned telemetry includes timestamps, estimated attitude, angular rates, controller errors, commanded wheel torques, measured wheel speeds, supply voltage, and fault flags. Logging should make experiments repeatable.

## Interfaces to define during implementation

| Interface | Initial design question |
|---|---|
| IMU bus | I2C or SPI; sample rate and timestamping |
| Motor control | PWM, current control, or motor-driver command protocol |
| Wheel feedback | Encoder or tachometer resolution |
| Power | Regulated rails, current limits, emergency cutoff |
| Telemetry | USB serial initially; wireless link optional |
| Mechanical frame | Axis alignment, bearing support, guarding, vibration |

## Verification plan

1. Verify sensor identity, bus communication, and calibration on a stationary bench.
2. Compare estimator output against known static orientations.
3. Test each motor driver without an attached wheel, then with a guarded wheel at low speed.
4. Verify wheel direction, speed feedback, and emergency stop.
5. Compare simulation predictions with measured bench data.
6. Test integrated control one axis at a time before attempting three-axis operation.

All results should include setup, units, firmware/software revision, and observed limitations.
