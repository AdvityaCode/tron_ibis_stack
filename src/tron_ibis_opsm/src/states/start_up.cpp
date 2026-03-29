#include <tron_ibis_opsm/states/start_up.hpp>

namespace tron_ibis_opsm {

StartUpState::StartUpState() : IbisStateBase(RobotState::START_UP) {
    std::cout << "[StartUpState] Constructor called" << std::endl;
}

void StartUpState::onEntry(IbisContext& ctx) {
    std::cout << "[StartUpState] onEntry() - Entering START_UP state" << std::endl;
    std::cout << "[StartUpState] Initializing robot startup sequence..." << std::endl;
    startup_ticks_ = 0;
    (void)ctx;
}

void StartUpState::onExit(IbisContext& ctx) {
    std::cout << "[StartUpState] onExit() - Exiting START_UP state" << std::endl;
    std::cout << "[StartUpState] Startup sequence complete" << std::endl;
    (void)ctx;
}

IbisStatus StartUpState::execute(IbisContext& ctx, IbisOutput& output) {
    // During startup, command the robot to stand up
    output.mode_command = "stand";
    
    // Zero velocity during startup
    output.cmd_vel.linear.x = 0.0;
    output.cmd_vel.linear.y = 0.0;
    output.cmd_vel.angular.z = 0.0;
    
    (void)ctx;
    return IbisStatus{true, ""};
}

RobotState StartUpState::checkTransition(const IbisContext& ctx) const {
    startup_ticks_++;

    // Auto-transition to SIT after 2 seconds (40 ticks at 20 Hz)
    if (startup_ticks_ >= 40) {
        std::cout << "[StartUpState] Startup complete — transitioning to SIT" << std::endl;
        return RobotState::SIT;
    }

    if (ctx.state_request == "error_shutdown") {
        std::cout << "[StartUpState] Transition requested to ERROR_SHUTDOWN" << std::endl;
        return RobotState::ERROR_SHUTDOWN;
    }

    return RobotState::START_UP;
}

const char* StartUpState::name() const {
    return "StartUpState";
}

} // namespace tron_ibis_opsm