#!/bin/bash
# test.sh - Test runner script for crest robot monorepo
# Searches for test executables and prompts to run each one

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
BUILD_DIR="$SCRIPT_DIR/../build"
INSTALL_DIR="$SCRIPT_DIR/../install"

# Color output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

print_header() {
    echo -e "${GREEN}=== $1 ===${NC}"
}

print_error() {
    echo -e "${RED}ERROR: $1${NC}"
}

print_info() {
    echo -e "${BLUE}$1${NC}"
}

print_success() {
    echo -e "${GREEN}✓ $1${NC}"
}

print_warning() {
    echo -e "${YELLOW}WARNING: $1${NC}"
}

# Find and run test executables
run_tests() {
    print_header "Searching for Test Executables"

    if [ ! -d "$BUILD_DIR" ]; then
        print_error "Build directory not found: $BUILD_DIR"
        print_error "Please run ./build.sh build first"
        exit 1
    fi

    # Source ROS environment if available
    if [ -f "/opt/ros/humble/setup.bash" ]; then
        source /opt/ros/humble/setup.bash
    fi

    # Source install directory if available
    if [ -f "$INSTALL_DIR/setup.bash" ]; then
        source "$INSTALL_DIR/setup.bash"
    fi

    # Find all executables starting with test_
    mapfile -t test_executables < <(find "$BUILD_DIR" -type f -executable -name "test_*" 2>/dev/null)

    if [ ${#test_executables[@]} -eq 0 ]; then
        print_warning "No test executables found in $BUILD_DIR"
        print_info "Test executables should be named with 'test_' prefix"
        exit 0
    fi

    print_success "Found ${#test_executables[@]} test executable(s)"
    echo ""

    passed_tests=0
    failed_tests=0
    skipped_tests=0
    passed_list=()
    failed_list=()
    skipped_list=()

    # Prompt to run each test
    for test_exe in "${test_executables[@]}"; do
        test_name=$(basename "$test_exe")
        relative_path=${test_exe#$BUILD_DIR/}

        echo -e "${BLUE}Test found: ${NC}${relative_path}"

        read -p "Run this test? (y/n/e): " -n 1 -r
        echo ""

        if [[ $REPLY =~ ^[Ee]$ ]]; then
            print_info "Exiting test run early..."
            echo ""
            break
        elif [[ $REPLY =~ ^[Yy]$ ]]; then
            print_header "Running: $test_name"

            if "$test_exe" </dev/null; then
                print_success "$test_name passed"
                ((passed_tests++))
                passed_list+=("$test_name")
            else
                print_error "$test_name failed (exit code: $?)"
                ((failed_tests++))
                failed_list+=("$test_name")
            fi
        else
            print_info "Skipping $test_name"
            ((skipped_tests++))
            skipped_list+=("$test_name")
        fi

        echo ""
    done

    # Print summary
    print_header "Test Summary"
    echo -e "${GREEN}Passed:  ${passed_tests}${NC}"
    if [ ${#passed_list[@]} -gt 0 ]; then
        for test in "${passed_list[@]}"; do
            echo -e "  ${GREEN}✓${NC} $test"
        done
    fi
    echo ""

    echo -e "${RED}Failed:  ${failed_tests}${NC}"
    if [ ${#failed_list[@]} -gt 0 ]; then
        for test in "${failed_list[@]}"; do
            echo -e "  ${RED}✗${NC} $test"
        done
    fi
    echo ""

    echo -e "${YELLOW}Skipped: ${skipped_tests}${NC}"
    if [ ${#skipped_list[@]} -gt 0 ]; then
        for test in "${skipped_list[@]}"; do
            echo -e "  ${YELLOW}-${NC} $test"
        done
    fi
    echo ""

    echo -e "Total:   ${#test_executables[@]}"

    if [ $failed_tests -gt 0 ]; then
        exit 1
    fi
}

# Main
main() {
    run_tests
}

main "$@"
