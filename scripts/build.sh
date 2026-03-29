#!/bin/bash
# build.sh - Build script for crest robot monorepo
# Handles non-ROS library builds, ROS colcon builds, formatting, and linting

set -e

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
BUILD_DIR="$SCRIPT_DIR/../build"
INSTALL_DIR="$SCRIPT_DIR/../install"
LOG_DIR="$SCRIPT_DIR/../log"
SRC_DIR="$SCRIPT_DIR/../src"

# Color output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

print_header() {
    echo -e "${GREEN}=== $1 ===${NC}"
}

print_error() {
    echo -e "${RED}ERROR: $1${NC}"
}

print_warning() {
    echo -e "${YELLOW}WARNING: $1${NC}"
}

print_usage() {
    cat << EOF
Usage: ./build.sh [command]

Commands:
  build              Build everything (non-ROS libs, then ROS packages)
  rebuild            Clean and build everything
  clean              Remove all build/install/log directories
  
  build-libs         Build only non-ROS libraries
  build-ros          Build only ROS packages
  
  format             Format all source code
  lint               Lint all source code (read-only)
  lint-fix           Lint with auto-fix enabled

  help               Show this message
EOF
}

# Build non-ROS libraries
build_non_ros_libs() {
    print_header "Building Non-ROS Libraries"
    
    if [ ! -d "$SRC_DIR/shared_libraries/non_ros" ]; then
        print_warning "No non-ROS libraries found"
        print_warning $SRC_DIR
        return
    fi
    
    # Create shared build/install directories
    mkdir -p "$BUILD_DIR/shared_libraries"
    mkdir -p "$INSTALL_DIR/shared_libraries"
    
    # Build each non-ROS library
    for lib_dir in "$SRC_DIR/shared_libraries/non_ros"/*; do
        if [ ! -d "$lib_dir" ]; then
            continue
        fi
        
        lib_name=$(basename "$lib_dir")
        print_header "Building $lib_name"
        
        lib_build_dir="$BUILD_DIR/shared_libraries/$lib_name"
        lib_install_dir="$INSTALL_DIR/shared_libraries/$lib_name"
        
        mkdir -p "$lib_build_dir"
        
        cd "$lib_build_dir"
        cmake "$lib_dir" \
            -DCMAKE_INSTALL_PREFIX="$lib_install_dir" \
            -DCMAKE_BUILD_TYPE=Release \
            -DBUILD_TESTS=ON
        make -j$(nproc)
        make install
        
        cd "$SCRIPT_DIR"
        echo -e "${GREEN}✓ Built $lib_name${NC}"
    done
}

# Build ROS packages
build_ros_packages() {
    print_header "Building ROS Packages"

    # Set up environment
    if [ ! -f "/opt/ros/humble/setup.bash" ]; then
        print_error "ROS 2 not found. Please install ROS 2 Humble"
        return 1
    fi

    source /opt/ros/humble/setup.bash

    # Set CMAKE_PREFIX_PATH to find shared libraries
    # Add each non-ROS library's install directory to CMAKE_PREFIX_PATH
    for lib_dir in "$INSTALL_DIR/shared_libraries"/*; do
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

    cd "$SRC_DIR"

    echo -e "${GREEN} Navigating to $SRC_DIR${NC}"

    colcon build \
        --parallel-workers 2 \
        --symlink-install \
        --build-base "$BUILD_DIR" \
        --install-base "$INSTALL_DIR" \

    # After build, source the install to populate LD_LIBRARY_PATH, then configure executables
    source "$INSTALL_DIR/setup.bash"
    export LD_LIBRARY_PATH=/opt/drake/lib:$LD_LIBRARY_PATH
    configure_tartarus_executables
}

# Clean build artifacts
clean_build() {
    print_header "Cleaning Build Artifacts"
    
    rm -rf "$BUILD_DIR"
    rm -rf "$INSTALL_DIR"
    rm -rf "$LOG_DIR"
    
    echo -e "${GREEN}✓ Clean complete${NC}"
}

# Format code
format_code() {
    print_header "Formatting Code"
    
    # Format non-ROS libraries
    find "$SRC_DIR/shared_libraries/non_ros" \
        -name "*.cpp" -o -name "*.hpp" -o -name "*.h" | \
        xargs clang-format -i 2>/dev/null || print_warning "clang-format not found"
    
    # Format ROS packages
    find "$SRC_DIR" -path "*/shared_libraries" -prune -o \
        -name "*.cpp" -o -name "*.hpp" -o -name "*.h" -print | \
        xargs clang-format -i 2>/dev/null || print_warning "clang-format not found"
    
    echo -e "${GREEN}✓ Format complete${NC}"
}

# Lint code
lint_code() {
    print_header "Linting Code"
    
    if [ ! -f "$BUILD_DIR/compile_commands.json" ]; then
        print_warning "compile_commands.json not found. Building first..."
        build_non_ros_libs
        build_ros_packages
    fi
    
    # Lint non-ROS libraries
    for lib_dir in "$SRC_DIR/shared_libraries/non_ros"/*; do
        if [ ! -d "$lib_dir" ]; then
            continue
        fi
        
        lib_name=$(basename "$lib_dir")
        lib_build_dir="$BUILD_DIR/shared_libraries/$lib_name"
        
        if [ -f "$lib_build_dir/compile_commands.json" ]; then
            clang-tidy -p "$lib_build_dir" \
                "$lib_dir"/*.cpp 2>/dev/null || true
        fi
    done
    
    # Lint ROS packages
    run-clang-tidy -p "$BUILD_DIR" "$SRC_DIR" 2>/dev/null || \
        print_warning "clang-tidy not available or no issues found"
    
    echo -e "${GREEN}✓ Lint complete${NC}"
}

# Lint with auto-fix
lint_fix_code() {
    print_header "Linting Code with Auto-Fix"
    
    if [ ! -f "$BUILD_DIR/compile_commands.json" ]; then
        print_warning "compile_commands.json not found. Building first..."
        build_non_ros_libs
        build_ros_packages
    fi
    
    run-clang-tidy -fix -p "$BUILD_DIR" "$SRC_DIR" 2>/dev/null || \
        print_warning "clang-tidy not available"
    
    echo -e "${GREEN}✓ Auto-fix complete${NC}"
}

# Main
main() {
    case "${1:-help}" in
        build)          build_non_ros_libs && build_ros_packages ;;
        rebuild)        clean_build && build_non_ros_libs && build_ros_packages ;;
        clean)          clean_build ;;
        build-libs)     build_non_ros_libs ;;
        build-ros)      build_ros_packages ;;
        format)         format_code ;;
        lint)           lint_code ;;
        lint-fix)       lint_fix_code ;;
        help)           print_usage ;;
        *)              print_error "Unknown command: $1" && print_usage && exit 1 ;;
    esac
}

main "$@"
