#include <tron_ibis_opsm/states/fault_hold.hpp>

namespace tron_ibis_opsm {

FaultHoldState::FaultHoldState() : IbisStateBase(RobotState::FAULT_HOLD) {}

void FaultHoldState::onEntry(IbisContext& ctx) {
    // Called when entering FAULT_HOLD state
    // TODO: Log fault condition, stop all motion
}

void FaultHoldState::onExit(IbisContext& ctx) {
    // Called when exiting FAULT_HOLD state
    // TODO: Clear fault flags
}

IbisStatus FaultHoldState::execute(IbisContext& ctx, IbisOutput& output) {
    // Main state logic - runs every tick
    // Robot is in fault/emergency hold - stop all motion
    
    // Send sit or hold command for safety
    output.mode_command = "sit";
    
    // Zero all commands
    output.cmd_vel.linear.x = 0.0;
    output.cmd_vel.linear.y = 0.0;
    output.cmd_vel.angular.z = 0.0;
    
    return IbisStatus{true, ""};
}

RobotState FaultHoldState::checkTransition(const IbisContext& ctx) const {
    // Check for recovery or shutdown requests
    if (ctx.state_request == "recover") {
        return RobotState::STAND_IDLE;
    }
    if (ctx.state_request == "error_shutdown") {
        return RobotState::ERROR_SHUTDOWN;
    }
    
    return RobotState::FAULT_HOLD; // Stay in fault hold
}

const char* FaultHoldState::name() const {
    return "FaultHoldState";
}

} // namespace tron_ibis_opsm