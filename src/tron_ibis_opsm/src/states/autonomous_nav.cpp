#include <tron_ibis_opsm/states/autonomous_nav.hpp>

namespace tron_ibis_opsm {

AutonomousNavState::AutonomousNavState() : IbisStateBase(RobotState::AUTONOMOUS_NAV) {}

void AutonomousNavState::onEntry(IbisContext& ctx) {
    // Called when entering AUTONOMOUS_NAV state
    // TODO: Initialize autonomous navigation
}

void AutonomousNavState::onExit(IbisContext& ctx) {
    // Called when exiting AUTONOMOUS_NAV state
    // TODO: Stop autonomous navigation
}

IbisStatus AutonomousNavState::execute(IbisContext& ctx, IbisOutput& output) {
    // Main state logic - runs every tick
    // Forward navigation stack commands to robot
    
    // Send walk command
    output.mode_command = "walk";
    
    // Forward navigation velocity commands
    output.cmd_vel = ctx.nav_cmd;
    
    return IbisStatus{true, ""};
}

RobotState AutonomousNavState::checkTransition(const IbisContext& ctx) const {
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
    if (ctx.state_request == "teleop_map") {
        return RobotState::TELEOP_MAP;
    }
    if (ctx.state_request == "stop" || ctx.emergency_requested) {
        return RobotState::FAULT_HOLD;
    }

    return RobotState::AUTONOMOUS_NAV;
}

const char* AutonomousNavState::name() const {
    return "AutonomousNavState";
}

} // namespace tron_ibis_opsm