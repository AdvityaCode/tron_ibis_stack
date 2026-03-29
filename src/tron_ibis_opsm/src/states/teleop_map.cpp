#include <tron_ibis_opsm/states/teleop_map.hpp>

namespace tron_ibis_opsm {

TeleopMapState::TeleopMapState() : IbisStateBase(RobotState::TELEOP_MAP) {}

void TeleopMapState::onEntry(IbisContext& ctx) {
    // Called when entering TELEOP_MAP state
    // TODO: Initialize teleoperation mapping mode
    (void)ctx; // Suppress unused parameter warning
}

void TeleopMapState::onExit(IbisContext& ctx) {
    // Called when exiting TELEOP_MAP state
    (void)ctx; // Suppress unused parameter warning
}

IbisStatus TeleopMapState::execute(IbisContext& ctx, IbisOutput& output) {
    // Main state logic - runs every tick
    // Teleoperation while building a map (SLAM mode)
    
    // Send walk command
    output.mode_command = "walk";
    
    // Forward joystick velocity commands
    output.cmd_vel = ctx.joy_cmd;
    
    // TODO: Enable mapping/SLAM features
    
    return IbisStatus{true, ""};
}

RobotState TeleopMapState::checkTransition(const IbisContext& ctx) const {
    // Check for state transition requests
    if (ctx.state_request == "stand") {
        return RobotState::STAND_IDLE;
    }
    if (ctx.state_request == "sit") {
        return RobotState::SIT;
    }
    if (ctx.state_request == "teleop_walk") {
        return RobotState::TELEOP_WALK;
    }
    if (ctx.state_request == "autonomous") {
        return RobotState::AUTONOMOUS_NAV;
    }
    if (ctx.state_request == "stop" || ctx.emergency_requested) {
        return RobotState::FAULT_HOLD;
    }

    return RobotState::TELEOP_MAP;
}

const char* TeleopMapState::name() const {
    return "TeleopMapState";
}

} // namespace tron_ibis_opsm