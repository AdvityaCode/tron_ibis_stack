# tron_ibis_opsm

Operational State Machine (OPSM) for IBIS. Manages robot operational modes, coordinates transitions between motion states, and acts as the central authority for what the robot is allowed to do at any given time.

Uses the `crest_state_machine` shared library.

## States

Code currently is not updated with the state machine below, but when being developed in the future, it should be modelled after the diagram.

 ![Image](https://github.com/user-attachments/assets/199a80e6-16de-4d7c-a4b2-dc6d3ae62604)

| State | Description |
|----|----|
| `START_UP` | Initial startup sequence — transitions to SIT or ERROR_SHUTDOWN |
| `SIT` | Robot in sitting position (safe resting state) |
| `STAND_IDLE` | Robot standing, idle, ready for commands (primary hub state) |
| `TELEOP_WALK` | Joystick-controlled walking |
| `TELEOP_MAP` | Joystick-controlled walking with LiDAR/ZED SLAM active |
| `AUTONOMOUS_NAV` | Autonomous navigation via nav stack |
| `ARM_CONTROL` | Arm manipulation mode (if equipped) |
| `FAULT_HOLD` | Emergency fault — all motion stopped, awaiting recovery |
| `ERROR_SHUTDOWN` | Terminal error state requiring manual intervention |
| `CLEAN_SHUTDOWN` | Graceful shutdown sequence (terminal state) |

## Build

```bash
cd ~/ros2_ws
colcon build --packages-select tron_ibis_opsm
source install/setup.bash
```

## Run

```bash
ros2 run tron_ibis_opsm opsm_node
```

Transitions are requested by publishing a state name string to `/tron_ibis/opsm/request_state`. The OPSM validates whether the transition is legal from the current state before executing it.

## Architecture

Each state is implemented as its own `.cpp` file with four methods:

* `onEntry(ctx)` — called once when entering the state
* `onExit(ctx)` — called once when leaving the state
* `execute(ctx, output)` — runs every tick; fills `cmd_vel` and `mode_command`
* `checkTransition(ctx)` — returns the next state or stays current

The shared `IbisContext` carries joystick commands, nav commands, robot status, and state requests between the node and all states.