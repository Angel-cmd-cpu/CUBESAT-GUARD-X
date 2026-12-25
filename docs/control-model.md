# Control Model and Simulation Notes

## Scope

The current code implements a **single-axis educational reaction-wheel model**. It is not a three-axis spacecraft model and does not model an IMU, motor electrical dynamics, friction, flexible structures, or a real motor driver.

## Sign convention

- \(\theta\): spacecraft body angle, radians.
- \(\omega\): spacecraft body angular rate, radians per second.
- \(J\): spacecraft body moment of inertia about the modelled axis, kg m².
- \(u\): reaction-wheel motor torque applied to the wheel, N m.
- \(h\): wheel angular momentum, N m s.
- \(d\): external disturbance torque on the spacecraft body, N m.

The idealised body equation is:

\[
J\dot{\omega}=d-u
\]

and the ideal wheel momentum equation is:

\[
\dot h=u
\]

The equal-and-opposite internal torque is why accelerating the wheel produces a body torque in the opposite direction.

## PID control

The controller uses the body-angle error relative to a zero-angle target:

\[
e=\theta
\]

\[
u_{raw}=J(K_p e+K_d\omega+K_i\int e\,dt)
\]

The command is clipped to the configured wheel motor torque limit. The integral term uses a basic conditional-integration anti-windup rule. Wheel momentum is also limited; once a wheel reaches its configured momentum boundary, commands that would push it farther into saturation are blocked.

The sign convention above assumes positive wheel torque increases wheel momentum and applies negative torque to the body. Gains are illustrative starting values, not tuned hardware parameters.

## Numerical integration

The script uses a fixed-step semi-implicit Euler update. This is intentionally simple and readable. Before using the model for design decisions, compare it with a higher-order integrator and perform time-step sensitivity checks.

## Known limitations

- One rotational axis only.
- Ideal rigid body and ideal reaction wheel.
- No motor electrical or mechanical dynamics, bearing friction, imbalance, vibration, or sensor noise.
- No actuator allocation across three wheels.
- No attitude estimator or coordinate-frame transformations.
- No hardware validation.

## Reproducibility

Run:

```bash
python simulations/reaction_wheel_1d.py
```

The script prints its model parameters and final state. Modify the constants near the top of the file to explore controller gains, initial angle, torque limits, and simulation duration. Record the exact parameters when sharing results.
