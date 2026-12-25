# CUBESAT-GUARD X

An open-source educational project exploring three-axis attitude determination and control concepts for CubeSat-class spacecraft.

> **Project status:** Early design and prototyping. The repository includes a documented system concept, a simplified single-axis reaction-wheel simulation, and first-stage ESP32 + MPU6050 sensor bring-up firmware. The firmware has not yet been reported as hardware-tested. No three-axis hardware demonstration, flight readiness, or space qualification is claimed.

## Selected development baseline

- **Controller:** classic ESP32 DevKit-style board
- **IMU:** MPU6050 (3-axis gyroscope + 3-axis accelerometer)
- **Development approach:** simulation and hardware bring-up in parallel
- **Initial firmware milestone:** I2C detection, stationary gyro-bias calibration, roll/pitch complementary filter, and CSV telemetry
- **Actuation:** reaction-wheel motors are not yet selected or driven by the firmware

**Sensor limitation:** MPU6050 has no magnetometer. Roll and pitch can be estimated from gyro + accelerometer under suitable motion conditions; yaw integrated from the gyroscope alone will drift and is not an absolute heading.

## Project goals

- Learn and document inertial sensing and attitude estimation.
- Model reaction-wheel torque and spacecraft rotational dynamics.
- Develop feedback-control algorithms in simulation before motor integration.
- Build a safe ground-based educational prototype incrementally.
- Publish reproducible tests, assumptions, limitations, and design decisions.

## Repository layout

```text
CUBESAT-GUARD-X/
├── README.md
├── LICENSE
├── docs/
│   ├── system-architecture.md
│   ├── control-model.md
│   └── wiring-and-bringup.md
├── hardware/
│   └── bill-of-materials.md
├── firmware/
│   └── esp32_mpu6050/
│       ├── README.md
│       └── esp32_mpu6050.ino
└── simulations/
    ├── README.md
    └── reaction_wheel_1d.py
```

## Run the current simulation

Python 3.9+; standard library only:

```bash
python simulations/reaction_wheel_1d.py
```

This is an idealised single-axis learning model, not a validated three-axis simulator.

## First hardware milestone: IMU telemetry

See [wiring and bench bring-up](docs/wiring-and-bringup.md) and [firmware instructions](firmware/esp32_mpu6050/README.md).

The initial sketch targets a classic ESP32 DevKit-style board and MPU6050 at I2C address 0x68. It streams CSV data at 115200 baud. It does not drive motors.

## Development status

- [x] Initial project documentation
- [x] Simplified single-axis reaction-wheel simulation
- [x] Selected ESP32 + MPU6050 baseline
- [x] Initial sensor bring-up firmware added (not yet hardware-verified)
- [x] Wiring and bench-test procedure documented
- [ ] Hardware sensor test and captured serial log
- [ ] Sensor calibration characterisation
- [ ] Three-axis rigid-body simulation and wheel allocation
- [ ] Improved attitude estimation and coordinate-frame validation
- [ ] Motor/driver selection and guarded bench tests
- [ ] Closed-loop hardware control
- [ ] Repeatable test reports and telemetry visualisation

Checkboxes indicate repository artifacts or work status only; planned and unverified items are not presented as completed tests.

## Safety and scope

This is an educational ground prototype. Keep motors disconnected during the initial IMU test. Do not power motors from the ESP32 3.3 V rail. Before spinning any rotor, use a suitable motor driver and external supply, current limiting, an emergency stop, secure mounting, and mechanical guarding. This project is not intended for an operational spacecraft.

## Contributing

Issues and pull requests are welcome. Include reproducible steps, software and hardware versions, units, and test conditions. Clearly distinguish simulation output from measured hardware results.

## License

MIT License; see [LICENSE](LICENSE).
