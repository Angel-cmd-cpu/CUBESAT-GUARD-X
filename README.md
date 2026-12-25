# CUBESAT-GUARD X

An open-source educational project exploring three-axis attitude determination and control concepts for CubeSat-class spacecraft.

> **Project status:** Early design and software-prototyping stage. The repository currently contains a documented system concept and a simplified, single-axis reaction-wheel simulation. It is not flight hardware, and no three-axis hardware demonstration or space qualification is claimed.

## Goals

- Explore how an IMU can provide attitude and angular-rate measurements.
- Study reaction-wheel torque and spacecraft rotational dynamics.
- Develop and test feedback-control algorithms in simulation before hardware integration.
- Document design decisions, limitations, test results, and future improvements.
- Make the learning material accessible to students and open-source contributors.

## Proposed system

The intended educational demonstrator is based on an ESP32-class controller, an IMU, and three independently driven reaction wheels arranged along approximately orthogonal body axes. The software concept is divided into:

1. **Sensing:** acquire gyroscope and accelerometer data; add magnetometer data if the selected sensor and environment support it.
2. **Estimation:** estimate attitude and angular rate using a documented sensor-fusion method.
3. **Control:** calculate desired wheel torques from attitude and rate errors.
4. **Actuation:** drive wheel motors through suitable motor drivers while monitoring speed and current limits.
5. **Telemetry:** log sensor readings, controller outputs, wheel speeds, and fault states.

This is a proposed architecture, not a completed or validated implementation. Exact components and interfaces will be recorded as they are selected and tested.

## Repository layout

```text
CUBESAT-GUARD-X/
├── README.md
├── LICENSE
├── docs/
│   ├── system-architecture.md
│   └── control-model.md
└── simulations/
    ├── README.md
    └── reaction_wheel_1d.py
```

## Quick start: run the educational simulation

The current simulation uses only the Python standard library (Python 3.9+).

```bash
python simulations/reaction_wheel_1d.py
```

It models one rotational axis, a rigid spacecraft body, an ideal reaction wheel, actuator torque limits, and a PID controller. It prints a short run summary. This model is for learning and controller prototyping; it is not a substitute for a validated multi-axis spacecraft simulator.

## Current scope and limitations

- [x] Initial project documentation
- [x] Simplified single-axis reaction-wheel simulation
- [ ] Three-axis rigid-body simulation
- [ ] Sensor-fusion implementation and recorded sensor dataset
- [ ] ESP32 firmware and hardware interface
- [ ] Bench testing and repeatable test reports
- [ ] Fault handling and telemetry dashboard

The checked items describe files or work currently present in this repository. Unchecked items are planned work, not completed features.

## Safety and engineering note

This project is an educational ground prototype. Do not connect motors, batteries, or moving reaction wheels without suitable mechanical guarding, current limiting, and supervision. Nothing in this repository is intended for use on an operational spacecraft.

## Contributing

Issues and pull requests are welcome. Please distinguish simulated results from measured hardware results, include steps to reproduce tests, and document assumptions and units.

## License

Released under the MIT License. See [LICENSE](LICENSE).
