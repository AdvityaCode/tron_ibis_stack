#!/bin/bash

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"

sudo $SCRIPT_DIR/../src/shared_libraries/non_ros/jcs_driver/scripts/helper_scripts/realtime/configure_for_rt.sh
