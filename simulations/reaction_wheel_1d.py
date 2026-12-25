"""Single-axis educational reaction-wheel attitude-control simulation.

Python 3.9+, standard library only.

This is an idealised ground-learning model, not flight software or a
three-axis spacecraft simulator. See docs/control-model.md.
"""

from dataclasses import dataclass
import math


@dataclass
class Parameters:
    body_inertia: float = 0.02       # kg m^2
    kp: float = 1.5                  # illustrative proportional gain
    kd: float = 0.35                 # illustrative derivative gain
    ki: float = 0.12                 # illustrative integral gain
    torque_limit: float = 0.02       # N m
    wheel_momentum_limit: float = 0.05  # N m s
    initial_angle_deg: float = 10.0
    disturbance_torque: float = 0.0  # N m
    dt: float = 0.01                 # s
    duration: float = 20.0           # s


def run_simulation(p: Parameters):
    """Return sampled states for a fixed-step, single-axis simulation."""
    if p.body_inertia <= 0 or p.dt <= 0 or p.duration <= 0:
        raise ValueError("Inertia, time step, and duration must be positive.")
    if p.torque_limit <= 0 or p.wheel_momentum_limit <= 0:
        raise ValueError("Actuator limits must be positive.")

    theta = math.radians(p.initial_angle_deg)
    omega = 0.0
    wheel_momentum = 0.0
    integral_error = 0.0
    samples = [(0.0, theta, omega, wheel_momentum, 0.0)]

    steps = int(p.duration / p.dt)
    for step in range(1, steps + 1):
        error = theta  # target angle is zero
        raw_torque = p.body_inertia * (
            p.kp * error + p.kd * omega + p.ki * integral_error
        )
        torque = max(-p.torque_limit, min(p.torque_limit, raw_torque))

        # Conditional integration: avoid integrating farther into torque saturation.
        if (
            abs(raw_torque) <= p.torque_limit
            or (raw_torque > p.torque_limit and error < 0)
            or (raw_torque < -p.torque_limit and error > 0)
        ):
            integral_error += error * p.dt

        # Prevent commands that would drive wheel momentum farther past its limit.
        if (
            (wheel_momentum >= p.wheel_momentum_limit and torque > 0)
            or (wheel_momentum <= -p.wheel_momentum_limit and torque < 0)
        ):
            torque = 0.0

        # Ideal internal wheel torque acts oppositely on the spacecraft body.
        angular_acceleration = (
            p.disturbance_torque - torque
        ) / p.body_inertia
        omega += angular_acceleration * p.dt
        theta += omega * p.dt
        wheel_momentum += torque * p.dt

        time_s = step * p.dt
        samples.append((time_s, theta, omega, wheel_momentum, torque))

    return samples


def main():
    params = Parameters()
    samples = run_simulation(params)
    _, final_angle, final_rate, final_momentum, _ = samples[-1]

    print("CUBESAT-GUARD X | single-axis educational simulation")
    print(f"Time simulated:       {params.duration:.2f} s")
    print(f"Initial body angle:   {params.initial_angle_deg:.2f} deg")
    print(f"Final body angle:     {math.degrees(final_angle):.4f} deg")
    print(f"Final angular rate:   {final_rate:.6f} rad/s")
    print(f"Final wheel momentum: {final_momentum:.6f} N m s")
    print("Note: idealised simulation only; not hardware validation.")


if __name__ == "__main__":
    main()
