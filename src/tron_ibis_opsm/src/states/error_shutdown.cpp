#include <tron_ibis_opsm/states/error_shutdown.hpp>

namespace tron_ibis_opsm {

ErrorShutdownState::ErrorShutdownState() : IbisStateBase(RobotState::ERROR_SHUTDOWN) {}

void ErrorShutdownState::onEntry(IbisContext& ctx) {
    // Called when entering ERROR_SHUTDOWN state
    // TODO: Log error, prepare for emergency shutdown
}

void ErrorShutdownState::onExit(IbisContext& ctx) {
    // Called when exiting ERROR_SHUTDOWN state
}

IbisStatus ErrorShutdownState::execute(IbisContext& ctx, IbisOutput& output) {
    // Main state logic - runs every tick
    // Shutdown due to error - make robot safe
    
    // Send sit command for safe position
    output.mode_command = "sit";
    
    // Zero all commands
    output.cmd_vel.linear.x = 0.0;
    output.cmd_vel.linear.y = 0.0;
    output.cmd_vel.angular.z = 0.0;
    
    return IbisStatus{true, ""};
}

RobotState ErrorShutdownState::checkTransition(const IbisContext& ctx) const {
    // This is a terminal state - no automatic transitions
    // Manual intervention required to restart
    
    return RobotState::ERROR_SHUTDOWN; // Stay in error shutdown
}

const char* ErrorShutdownState::name() const {
    return "ErrorShutdownState";
}

} // namespace tron_ibis_opsm