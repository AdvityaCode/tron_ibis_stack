# tron_ibis_joy_robot_bridge

Bridges Xbox controller input to robot commands. Converts joystick axes and button presses into `cmd_vel` Twist messages and OPSM state transition requests.

## Topics

| Topic | Type | Direction | Description |
|----|----|----|----|
| `/joy` | sensor_msgs/Joy | Subscribed | Raw Xbox controller input |
| `/tron_ibis/joy/cmd_vel` | Twist | Published | Velocity commands from joystick |
| `/tron_ibis/opsm/request_state` | String | Published | State transition requests |
| `/tron_ibis/state_cmd` | String | Published | Mode commands (stand, sit, walk) |

## Xbox Controller Mapping

| Input | Action |
|----|----|
| Left stick vertical | Forward / backward |
| Left stick horizontal | Strafe left / right |
| Right stick horizontal | Rotate |
| A (Button 0) | Stand |
| B (Button 1) | Sit |
| X (Button 2) | Walk |
| Y (Button 3) | Stop |
| LB (Button 4) | Height increase |
| RB (Button 5) | Height decrease |
| D-pad Up | Height increase |
| D-pad Down | Height decrease |
| Back (Button 6) | Emergency stop |
| Start (Button 7) | Light on |

Default speeds: `linear_speed = 0.3 m/s`, `angular_speed = 0.5 rad/s`. Deadzone: 0.15.

## Build

```bash
cd ~/ros2_ws
colcon build --packages-select tron_ibis_joy_robot_bridge
source install/setup.bash
```

## Running (Full Joystick Control Stack)

Four things need to be running. Open four terminals:

```bash
# Terminal 1 — Xbox controller driver
ros2 run joy joy_node

# Terminal 2 — WebSocket bridge to robot
ros2 launch websocket_tron_client websocket_tron_client.launch.py

# Terminal 3 — Joy to robot bridge (this package)
ros2 run tron_ibis_joy_robot_bridge joy_robot_bridge

# Terminal 4 — (optional) monitor any topic
ros2 topic echo /joy
ros2 topic info /joy
```

Active nodes when running:

```
/joy_node
/joy_robot_bridge
/websocket_robot_client
```

### Verify controller is connected

```bash
ros2 run joy joy_enumerate_devices
```


## Direct Robot Control (Without ROS)

### Setup



1. Turn the robot on
2. Connect PC to the robot's WiFi (see LimX documentation, Page 35 — wireless route)
3. Optionally keep an Ethernet cable to a building network for troubleshooting

### LimX Robot Manager

Access via browser at: **http://10.192.1.2:8080/**

### Postman — WebSocket Control

Use the **WebSocket Request** feature in Postman:

* URL: `ws://10.192.1.2:5000`

Send commands as JSON messages to control the robot directly (stand, sit, walk, etc.).

> Note: When controlling via C++ terminal code, commands need to be given letter by letter as the robot continuously sends responses back.

### ROS2 — Direct Twist Commands

```bash
ros2 topic pub /cmd_vel geometry_msgs/msg/Twist \
  "{linear: {x: 0.5, y: 0.0, z: 0.0}, angular: {x: 0.1, y: 0.0, z: 0.0}}" \
  --rate 30
```


