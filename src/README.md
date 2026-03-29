# Source Directory

Root directory for all ibis ros2 nodes and libraries.


## System Design

High Level ROS structure for IBIS. Still in the works.


 ![Image](https://github.com/user-attachments/assets/2def9c67-d3b7-4b6b-a477-291e3a0f4e14)

## Structure

* shared_libraries`/` - Common libraries shared across multiple packages
* `tron_ibis_joy_robot_bridge/` - Communication bridge between xbox controller and the tron
* `tron_ibis_gui/` - Graphical user interface components
* `websocket_tron_client/` - Websocket to control the tron using a computer.
* `tron_ibis_opsm/` - State machine implementation for system control


