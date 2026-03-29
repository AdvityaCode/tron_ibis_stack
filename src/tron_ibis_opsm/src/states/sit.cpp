#include <tron_ibis_opsm/states/sit.hpp>

namespace tron_ibis_opsm {

SitState::SitState() : IbisStateBase(RobotState::SIT) {
    std::cout << "[SitState] Constructor called" << std::endl;
}

void SitState::onEntry(IbisContext& ctx) {
    std::cout << "[SitState] onEntry() - Entering SIT state" << std::endl;
    std::cout << "[SitState] Commanding robot to sit down" << std::endl;
    (void)ctx;
}

void SitState::onExit(IbisContext& ctx) {
    std::cout << "[SitState] onExit() - Exiting SIT state" << std::endl;
    (void)ctx;
}

IbisStatus SitState::execute(IbisContext& ctx, IbisOutput& output) {
    // Send sit command to robot
    output.mode_command = "sit";
    
    // Zero velocity while sitting
    output.cmd_vel.linear.x = 0.0;
    output.cmd_vel.linear.y = 0.0;
    output.cmd_vel.angular.z = 0.0;
    
    (void)ctx;
    return IbisStatus{true, ""};
}

RobotState SitState::checkTransition(const IbisContext& ctx) const {
    // Check for state transition requests
    if (ctx.state_request == "stand") {
        std::cout << "[SitState] Transition requested to STAND_IDLE" << std::endl;
        return RobotState::STAND_IDLE;
    }

    if (ctx.state_request == "walk") {
        std::cout << "[SitState] Transition requested to TELEOP_WALK" << std::endl;
        return RobotState::TELEOP_WALK;
    }

    if (ctx.state_request == "shutdown") {
        std::cout << "[SitState] Transition requested to CLEAN_SHUTDOWN" << std::endl;
        return RobotState::CLEAN_SHUTDOWN;
    }
    if (ctx.emergency_requested) {
        std::cout << "[SitState] EMERGENCY - Transition to FAULT_HOLD" << std::endl;
        return RobotState::FAULT_HOLD;
    }
    
    return RobotState::SIT; // Stay sitting
}

const char* SitState::name() const {
    return "SitState";
}

} // namespace tron_ibis_opsm