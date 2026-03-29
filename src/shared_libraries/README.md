# Shared Libraries

Common libraries and utilities shared across multiple packages in the TRON IBIS stack.

## Structure

```
shared_libraries/
├── non_ros/          — Platform-independent libraries, no ROS dependencies
│   └── crest_state_machine/   — Header-only RT state machine framework
└── ros/              — ROS-dependent shared libraries
    ├── crest_zed_mapping/     — ZED2i camera SLAM (Docker, Jetson)
    └── crest_lidar_mapping/   — Livox Mid-360 LiDAR SLAM (Docker, Jetson)
```

## Packages

### Non-ROS

| Package | Description |
|----|----|
| [crest_state_machine](non_ros/crest_state_machine/) | Lightweight header-only C++ state machine framework for RT control loops |

### ROS

| Package | Description |
|----|----|
| [crest_zed_mapping](ros/crest_zed_mapping/) | Dockerised ZED2i stereo camera streaming and SLAM (perception, perception_plus, slam, localise modes) |
| [crest_lidar_mapping](ros/crest_lidar_mapping/) | Dockerised Livox Mid-360 LiDAR SLAM using GLIM (slam, slam_from_map, localise modes) |


