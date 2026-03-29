# Tron-Ibis Stack

This is the parent repository for the LIMX-Tron-based IBIS robot prototype's software.

## Repository Structure

### Core Packages

`src/example/example` Example todo

### Shared Libraries

### Configuration

`config/`
## Dependencies

Core dependencies:

* **ROS 2 Humble** - Robot Operating System framework
    * **Joy** - ROS2 built in package for reading gamepad
* **Drake** (installed at /opt/drake) - Robotics toolkit for simulation and control
* **Eigen3** >= 3.3 - Linear algebra library
* **CMake** >= 3.17 - Build system
* **C++20** compiler (GCC >= 10.1 or Clang)
* **Python** >= 3.10 - For Drake integration and utilities
* **glog** - Google logging library
* **GTest** - Google Test framework
* **pybind11** >= 2.9 - C++/Python bindings

Hardware dependencies:

Installation: See setup instructions below.

## Setup

## Build

```bash
./scripts/build.sh build
```
Builds all shared libraries first, then ROS packages. Output goes to `build/` and `install/`.

For incremental builds of specific packages:

```bash
colcon build --packages-select package_name
```

### Linking Against Non-ROS Libraries

The build system handles non-ROS libraries (from `src/shared_libraries/non_ros/`) separately from ROS packages. Non-ROS libraries are built first and installed to `install/shared_libraries/<lib_name>/`. The `build.sh` script automatically sets `CMAKE_PREFIX_PATH` so ROS packages can find them.

Refer to `docs/CMake.md` for more details on how to do this. 

## Run

### Simulation

*Note: Simulation launch not yet implemented.*

### Full System Hardware Launch

*Note: Full ROS 2 system launch not yet implemented.*

## Configuration

Robot parameters are centralized in `config/`:

* **robot.yaml**: Motor specs, joint conventions, physical dimensions, max torque limits per joint
* **constants.yaml**: Any constants for the robot
* **control_gains.yaml**: PID tuning, controller parameters
* **data_paths.yaml**: Paths for data sources like URDFs
* **topics.yaml**: List of topic names for ROS

## Testing

### Unit Tests

### Hardware Tests

### Log Analysis

Analyze logged data using the plotting utilities:

```bash
python3 logs/jcs_logs/plotter.py <log_file.csv> # For JCS motor level logs
python3 logs/ccm_logs/plotter.py <log_file.csv> # For higher level controller manager logs
```

## Troubleshooting
 
Refer to `docs/troubleshooting.md`

## Contributing

Refer to the project's coding standards and development guidelines.
