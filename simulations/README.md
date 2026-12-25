# Simulations

## Available model

`reaction_wheel_1d.py` is a dependency-free Python 3 simulation of one spacecraft rotational axis controlled by one ideal reaction wheel.

Run it from the repository root:

```bash
python simulations/reaction_wheel_1d.py
```

The script reports the initial and final body angle, final angular rate, and final wheel momentum. Its default case starts with a 10-degree body-angle offset and uses zero external disturbance.

## Important

This is a simplified educational model, not a three-axis simulation and not evidence of hardware performance. Read [the control-model notes](../docs/control-model.md) for equations, sign conventions, and limitations.
