# ROS Shared Libraries

Shared libraries that depend on ROS infrastructure. Deployed as Docker containers on NVIDIA Jetson Orin (JetPack 6, L4T r36.4.0).

## Packages

| Package | Description |
|---|---|
| [crest_zed_mapping](crest_zed_mapping/) | Dockerised ZED2i stereo camera streaming and SLAM (perception, perception_plus, slam, localise modes) |
| [crest_lidar_mapping](crest_lidar_mapping/) | Dockerised Livox Mid-360 LiDAR SLAM using GLIM (slam, slam_from_map, localise modes) |
