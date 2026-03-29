#include <tron_ibis_opsm/states/stand_idle.hpp>

namespace tron_ibis_opsm {

StandIdleState::StandIdleState() : IbisStateBase(RobotState::STAND_IDLE) {}

void StandIdleState::onEntry(IbisContext& ctx) {
    // Called when entering STAND_IDLE state
    // TODO: Initialize idle standing mode
}

void StandIdleState::onExit(IbisContext& ctx) {
    // Called when exiting STAND_IDLE state
}

IbisStatus StandIdleState::execute(IbisContext& ctx, IbisOutput& output) {
    // Main state logic - runs every tick
    // Robot is standing idle, waiting for commands
    
    // Keep robot in stand mode
    output.mode_command = "stand";
    
    // Zero velocity command
    output.cmd_vel.linear.x = 0.0;
    output.cmd_vel.linear.y = 0.0;
    output.cmd_vel.angular.z = 0.0;
    
    return IbisStatus{true, ""};
}

RobotState StandIdleState::checkTransition(const IbisContext& ctx) const {
    // Check for state transition requests
    if (ctx.state_request == "sit") {
        return RobotState::SIT;
    }
    if (ctx.state_request == "walk" || ctx.state_request == "teleop_walk") {
        return RobotState::TELEOP_WALK;
    }
    if (ctx.state_request == "teleop_map") {
        return RobotState::TELEOP_MAP;
    }
    if (ctx.state_request == "autonomous") {
        return RobotState::AUTONOMOUS_NAV;
    }
    if (ctx.state_request == "arm_control") {
        return RobotState::ARM_CONTROL;
    }
    if (ctx.state_request == "stop" || ctx.emergency_requested) {
        return RobotState::FAULT_HOLD;
    }

    return RobotState::STAND_IDLE;
}

const char* StandIdleState::name() const {
    return "StandIdleState";
}

} // namespace tron_ibis_opsm