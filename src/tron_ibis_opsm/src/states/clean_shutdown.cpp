#include <tron_ibis_opsm/states/clean_shutdown.hpp>

namespace tron_ibis_opsm {

CleanShutdownState::CleanShutdownState() : IbisStateBase(RobotState::CLEAN_SHUTDOWN) {}

void CleanShutdownState::onEntry(IbisContext& ctx) {
    // Called when entering CLEAN_SHUTDOWN state
    // TODO: Prepare for graceful shutdown
}

void CleanShutdownState::onExit(IbisContext& ctx) {
    // Called when exiting CLEAN_SHUTDOWN state
}

IbisStatus CleanShutdownState::execute(IbisContext& ctx, IbisOutput& output) {
    // Main state logic - runs every tick
    // Gracefully shutdown - put robot in safe sitting position
    
    // Send sit command
    output.mode_command = "sit";
    
    // Zero all commands
    output.cmd_vel.linear.x = 0.0;
    output.cmd_vel.linear.y = 0.0;
    output.cmd_vel.angular.z = 0.0;
    
    return IbisStatus{true, ""};
}

RobotState CleanShutdownState::checkTransition(const IbisContext& ctx) const {
    // This is a terminal state - no automatic transitions
    // System should shut down after this state completes its sequence
    
    return RobotState::CLEAN_SHUTDOWN; // Stay in clean shutdown
}

const char* CleanShutdownState::name() const {
    return "CleanShutdownState";
}

} // namespace tron_ibis_opsm