# Initial bill of materials (planning list)

This is a planning baseline, not a claim that parts have been purchased or tested. Confirm exact module variants and datasheets before ordering or wiring.

| Item | Initial selection | Purpose | Status |
|---|---|---|---|
| Microcontroller | Classic ESP32 DevKit-style board | Sensor acquisition and control prototyping | Selected for first firmware target |
| IMU | MPU6050 breakout (GY-521 style) | 3-axis gyro + 3-axis accelerometer | Selected for first sensor test |
| USB cable | Compatible data cable | Programming and serial telemetry | Required |
| Jumper wires | Female-female / as needed | Bench connections | Required |
| Breadboard | Suitable prototype board | Temporary low-current wiring | Optional |
| Reaction-wheel motors | To be selected after torque/inertia estimates | Actuation experiments | Not selected |
| Motor drivers | To be selected to match motors and supply | Motor control | Not selected |
| Wheel/rotor and bearings | To be designed and guarded | Momentum storage | Not selected |
| External motor supply | To be specified after motor selection | Motor power | Not selected |

## Selection criteria for future wheel hardware

Choose motors and drivers only after estimating required wheel torque, maximum wheel speed, rotor inertia, stored angular momentum, thermal limits, and safe current. Do not power motors from the ESP32 3.3 V rail. Add current limiting, an accessible emergency stop, and mechanical guarding before spinning any rotor.
