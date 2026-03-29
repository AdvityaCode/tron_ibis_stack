# Websocket for TRON_IBIS

WebSocket client for TRON robot

## Overview
Connects to the physical TRON robot via WebSocket and bridges ROS2 topics to robot commands.

## ROS2 Topics

### Subscribed Topics (Input to Robot)
| Topic | Type | Description |
|-------|------|-------------|
| `/cmd_vel` | `geometry_msgs/Twist` | Velocity commands (x, y, angular z) |
| `/robot/command` | `std_msgs/String` | Mode commands (stand, walk, sit, stop, etc.) |

### Published Topics (Output from Robot)
| Topic | Type | Description |
|-------|------|-------------|
| `/robot/telemetry` | `std_msgs/String` | Robot telemetry and status data |

## Supported Commands

### Mode Commands (via `/robot/command`)
- `stand` - Request stand mode
- `walk` - Request walk mode
- `sit` - Request sit down
- `stop` - Emergency stop
- `height_increase` - Increase body height
- `height_decrease` - Decrease body height
- `light_on` - Turn on lights
- `light_blink` - Blink lights

### Velocity Commands (via `/cmd_vel`)
- `linear.x` - Forward/backward velocity
- `linear.y` - Left/right strafe velocity
- `angular.z` - Rotation velocity

## Usage

### Launch
```bash
ros2 launch websocket_tron_client websocket_tron_client.launch.py
```

### Direct Run
```bash
ros2 run websocket_tron_client websocket_tron_client
```

## Dependencies
- rclcpp
- std_msgs
- geometry_msgs
- websocketpp
- nlohmann_json
- boost
- OpenSSL