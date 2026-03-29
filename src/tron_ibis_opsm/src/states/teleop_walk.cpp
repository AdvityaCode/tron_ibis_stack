#include <tron_ibis_opsm/states/teleop_walk.hpp>

namespace tron_ibis_opsm {

TeleopWalkState::TeleopWalkState() : IbisStateBase(RobotState::TELEOP_WALK) {
    std::cout << "[TeleopWalkState] Constructor called" << std::endl;
}

void TeleopWalkState::onEntry(IbisContext& ctx) {
    std::cout << "[TeleopWalkState] onEntry() - Entering TELEOP_WALK state" << std::endl;
    std::cout << "[TeleopWalkState] Joystick control enabled" << std::endl;
    (void)ctx;
}

void TeleopWalkState::onExit(IbisContext& ctx) {
    std::cout << "[TeleopWalkState] onExit() - Exiting TELEOP_WALK state" << std::endl;
    (void)ctx;
}

IbisStatus TeleopWalkState::execute(IbisContext& ctx, IbisOutput& output) {
    // Output parameter is kept for interface compatibility but not used
    (void)output;
    
    // Print velocity commands periodically for debugging
    static int counter = 0;
    if (counter++ % 20 == 0) { // Print every 20 executions (~1 second at 20Hz)
        std::cout << "[TeleopWalkState] Joy cmd - "
                  << "linear.x: " << ctx.joy_cmd.linear.x << ", "
                  << "linear.y: " << ctx.joy_cmd.linear.y << ", "
                  << "angular.z: " << ctx.joy_cmd.angular.z << std::endl;
    }
    
    return IbisStatus{true, ""};
}

RobotState TeleopWalkState::checkTransition(const IbisContext& ctx) const {
    // Check for state transition requests
    if (ctx.state_request == "stand") {
        std::cout << "[TeleopWalkState] Transition requested to STAND_IDLE" << std::endl;
        return RobotState::STAND_IDLE;
    }
    if (ctx.state_request == "sit") {
        std::cout << "[TeleopWalkState] Transition requested to SIT" << std::endl;
        return RobotState::SIT;
    }
    if (ctx.state_request == "teleop_map") {
        std::cout << "[TeleopWalkState] Transition requested to TELEOP_MAP" << std::endl;
        return RobotState::TELEOP_MAP;
    }
    if (ctx.state_request == "arm_control") {
        std::cout << "[TeleopWalkState] Transition requested to ARM_CONTROL" << std::endl;
        return RobotState::ARM_CONTROL;
    }
    if (ctx.state_request == "stop" || ctx.emergency_requested) {
        std::cout << "[TeleopWalkState] STOP/EMERGENCY - Transition to FAULT_HOLD" << std::endl;
        return RobotState::FAULT_HOLD;
    }

    return RobotState::TELEOP_WALK;
}

const char* TeleopWalkState::name() const {
    return "TeleopWalkState";
}

} // namespace tron_ibis_opsm