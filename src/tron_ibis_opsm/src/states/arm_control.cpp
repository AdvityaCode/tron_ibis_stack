#include <tron_ibis_opsm/states/arm_control.hpp>

namespace tron_ibis_opsm {

ArmControlState::ArmControlState() : IbisStateBase(RobotState::ARM_CONTROL) {}

void ArmControlState::onEntry(IbisContext& ctx) {
    // Called when entering ARM_CONTROL state
    // TODO: Initialize arm control mode
}

void ArmControlState::onExit(IbisContext& ctx) {
    // Called when exiting ARM_CONTROL state
}

IbisStatus ArmControlState::execute(IbisContext& ctx, IbisOutput& output) {
    // Main state logic - runs every tick
    // Control robot arm (if equipped)
    
    // Keep robot standing but allow arm movement
    output.mode_command = "stand";
    
    // Zero base velocity while controlling arm
    output.cmd_vel.linear.x = 0.0;
    output.cmd_vel.linear.y = 0.0;
    output.cmd_vel.angular.z = 0.0;
    
    // TODO: Forward arm control commands from joystick
    
    return IbisStatus{true, ""};
}

RobotState ArmControlState::checkTransition(const IbisContext& ctx) const {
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
    if (ctx.state_request == "stop" || ctx.emergency_requested) {
        return RobotState::FAULT_HOLD;
    }

    return RobotState::ARM_CONTROL;
}

const char* ArmControlState::name() const {
    return "ArmControlState";
}

} // namespace tron_ibis_opsm