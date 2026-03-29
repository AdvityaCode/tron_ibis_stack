#!/bin/bash
# setup.sh - Set up development environment for robot monorepo
# Sources ROS 2, sets up paths for shared libraries and configuration

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"

# Set configuration directory
export TRON_CONFIG_DIR="$SCRIPT_DIR/../config"
export CREST_CONFIG_DIR=$TARTARUS_CONFIG_DIR
export TRON_LOGS_DIR="$SCRIPT_DIR/../logs"
export SHARED_LIBRARIES_INSTALL_DIR="$SCRIPT_DIR/../install/shared_libraries"

mkdir -p "$TRON_LOGS_DIR/jcs_logs" 2>/dev/null # Create logs directory if it doesn't exist

# Set up ROS 2
if [ -f "/opt/ros/humble/setup.bash" ]; then
    source /opt/ros/humble/setup.bash
else
    echo "WARNING: ROS 2 Humble not found. Please install it first."
    echo "Instructions: https://docs.ros.org/en/humble/Installation.html"
    exit 1
fi

# Source ROS workspace
if [ -f "$SCRIPT_DIR/../install/setup.bash" ]; then
    source "$SCRIPT_DIR/../install/setup.bash"
else
    echo "WARNING: Workspace not built yet. Run './build.sh build' first."
fi

# Set CMAKE_PREFIX_PATH for shared libraries
# Add each non-ROS library's install directory to CMAKE_PREFIX_PATH
for lib_dir in "$SCRIPT_DIR/install/shared_libraries"/*; do
    if [ -d "$lib_dir" ]; then
        # Check for nested install directory (like jcs_driver structure)
        if [ -d "$lib_dir/install" ]; then
            for nested_lib in "$lib_dir/install"/*; do
                if [ -d "$nested_lib" ]; then
                    export CMAKE_PREFIX_PATH="$nested_lib:$CMAKE_PREFIX_PATH"
                fi
            done
        fi
        # Also add the top-level directory in case library uses standard layout
        export CMAKE_PREFIX_PATH="$lib_dir:$CMAKE_PREFIX_PATH"
    fi
done

# Print environment info
echo "====================================="
echo "         Environment Setup           "
echo "====================================="
echo "Config directory: $TRON_CONFIG_DIR"
echo "Build directory:  $SCRIPT_DIR/../build"
echo "Install directory: $SCRIPT_DIR/../install"
echo "Log directory:     $SCRIPT_DIR/../log"
echo ""
echo "Available commands:"
echo "  ./build.sh help              - see build options"
echo "  ./run.sh help                 - see run options"
echo "====================================="
