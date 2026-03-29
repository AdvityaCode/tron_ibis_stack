#pragma once
#include <geometry_msgs/msg/twist.hpp>
#include <std_msgs/msg/string.hpp>
#include <rclcpp/rclcpp.hpp>

namespace tron_ibis_opsm {

// State enum - MUST have COUNT as last value
enum class RobotState {
    START_UP,
    ERROR_SHUTDOWN,
    CLEAN_SHUTDOWN,
    SIT,
    FAULT_HOLD,
    TELEOP_WALK,
    TELEOP_MAP,
    STAND_IDLE,
    ARM_CONTROL,
    AUTONOMOUS_NAV,
    COUNT  // Required by StateManager
};

// Context holds data shared across states (inputs, sensor data, flags)
struct IbisContext {
    // Commands from different sources
    geometry_msgs::msg::Twist joy_cmd;
    geometry_msgs::msg::Twist nav_cmd;
    
    // Flags/requests
    bool emergency_requested{false};
    std::string state_request;  // "teleop", "autonomous", etc.
    
    // Robot feedback
    std::string robot_battery;
    std::string robot_status;
    
    // Timing
    rclcpp::Time current_time;
};

// Output is what states produce (commands, messages)
struct IbisOutput {
    geometry_msgs::msg::Twist cmd_vel;
    std::string mode_command;  // "stand", "walk", "sit"
};

// Status - execution result
struct IbisStatus {
    bool success{true};
    std::string error_message;
};

} // namespace tron_ibis_opsm