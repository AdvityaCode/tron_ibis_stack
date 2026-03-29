#include <rclcpp/rclcpp.hpp>
#include <crest_state_machine/StateManager.hpp>
#include <tron_ibis_opsm/types.hpp>
#include <tron_ibis_opsm/states/start_up.hpp>
#include <tron_ibis_opsm/states/stand_idle.hpp>
#include <tron_ibis_opsm/states/sit.hpp>
#include <tron_ibis_opsm/states/fault_hold.hpp>
#include <tron_ibis_opsm/states/error_shutdown.hpp>
#include <tron_ibis_opsm/states/clean_shutdown.hpp>
#include <tron_ibis_opsm/states/teleop_walk.hpp>
#include <tron_ibis_opsm/states/teleop_map.hpp>
#include <tron_ibis_opsm/states/autonomous_nav.hpp>
#include <tron_ibis_opsm/states/arm_control.hpp>

namespace tron_ibis_opsm {

using TronStateMachine = crest::StateManager<RobotState, IbisContext, IbisOutput, IbisStatus>;

class OPSMNode : public rclcpp::Node {
public:
    OPSMNode() : Node("tron_opsm") {
        // Create state machine - start in START_UP state
        state_machine_ = std::make_unique<TronStateMachine>(RobotState::START_UP);
        
        // Register all states
        state_machine_->registerState(
            RobotState::START_UP,
            std::make_unique<StartUpState>()
        );
        state_machine_->registerState(
            RobotState::STAND_IDLE,
            std::make_unique<StandIdleState>()
        );
        state_machine_->registerState(
            RobotState::SIT,
            std::make_unique<SitState>()
        );
        state_machine_->registerState(
            RobotState::FAULT_HOLD,
            std::make_unique<FaultHoldState>()
        );
        state_machine_->registerState(
            RobotState::ERROR_SHUTDOWN,
            std::make_unique<ErrorShutdownState>()
        );
        state_machine_->registerState(
            RobotState::CLEAN_SHUTDOWN,
            std::make_unique<CleanShutdownState>()
        );
        state_machine_->registerState(
            RobotState::TELEOP_WALK,
            std::make_unique<TeleopWalkState>()
        );
        state_machine_->registerState(
            RobotState::TELEOP_MAP,
            std::make_unique<TeleopMapState>()
        );
        state_machine_->registerState(
            RobotState::AUTONOMOUS_NAV,
            std::make_unique<AutonomousNavState>()
        );
        state_machine_->registerState(
            RobotState::ARM_CONTROL,
            std::make_unique<ArmControlState>()
        );
        
        // Subscribers (inputs)
        heartbeat_sub_ = create_subscription<std_msgs::msg::String>(
            "/tron_ibis/status/heartbeat", 10,
            [this](const std_msgs::msg::String::SharedPtr msg) {
                context_.robot_status = msg->data;
            }
        );

        battery_sub_ = create_subscription<std_msgs::msg::String>(
            "/tron_ibis/status/battery", 10,
            [this](const std_msgs::msg::String::SharedPtr msg) {
                context_.robot_battery = msg->data;
            }
        );

        // Subscriber for state requests
        state_request_sub_ = create_subscription<std_msgs::msg::String>(
            "/tron_ibis/opsm/request_state", 10,
            [this](const std_msgs::msg::String::SharedPtr msg) {
                RCLCPP_INFO(get_logger(), "Received state request: %s", msg->data.c_str());
                context_.state_request = msg->data;
            }
        );
                
        // Publisher (output) - state status
        state_status_pub_ = create_publisher<std_msgs::msg::String>(
            "/tron_ibis/opsm/state", 10
        );
        
        // Timer for state machine execution (20 Hz)
        timer_ = create_wall_timer(
            std::chrono::milliseconds(50),
            std::bind(&OPSMNode::update, this)
        );
        
        RCLCPP_INFO(get_logger(), "TRON OPSM initialized in state: %s", 
                    state_machine_->currentStateName());
        RCLCPP_INFO(get_logger(), "Publish to /tron_ibis/opsm/request_state to change states");
    }

private:
    void update() {
        // Update context timing
        context_.current_time = now();
        
        // Check if current state wants to transition
        RobotState next_state = state_machine_->checkTransition(context_);
        
        if (next_state != state_machine_->currentState()) {
            RCLCPP_INFO(get_logger(), "State transition: %s -> %s",
                       state_machine_->currentStateName(),
                       stateToString(next_state));
            
            state_machine_->transitionTo(next_state, context_);
        }
        
        // Execute current state
        IbisOutput output;
        IbisStatus status = state_machine_->execute(context_, output);
        
        if (status.success) {
            // Publish current state using the canonical enum-to-string form
            // (e.g. "START_UP", "STAND_IDLE") so GUI state colours match.
            std_msgs::msg::String state_msg;
            state_msg.data = stateToString(state_machine_->currentState());
            state_status_pub_->publish(state_msg);
        } else {
            RCLCPP_ERROR(get_logger(), "State execution error: %s", 
                        status.error_message.c_str());
        }
        
        // Clear one-shot requests
        context_.state_request.clear();
    }
    
    const char* stateToString(RobotState state) {
        switch(state) {
            case RobotState::START_UP: return "START_UP";
            case RobotState::STAND_IDLE: return "STAND_IDLE";
            case RobotState::SIT: return "SIT";
            case RobotState::FAULT_HOLD: return "FAULT_HOLD";
            case RobotState::ERROR_SHUTDOWN: return "ERROR_SHUTDOWN";
            case RobotState::CLEAN_SHUTDOWN: return "CLEAN_SHUTDOWN";
            case RobotState::TELEOP_WALK: return "TELEOP_WALK";
            case RobotState::TELEOP_MAP: return "TELEOP_MAP";
            case RobotState::AUTONOMOUS_NAV: return "AUTONOMOUS_NAV";
            case RobotState::ARM_CONTROL: return "ARM_CONTROL";
            default: return "UNKNOWN";
        }
    }
    
    std::unique_ptr<TronStateMachine> state_machine_;
    IbisContext context_;
    
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr heartbeat_sub_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr battery_sub_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr state_request_sub_;
    
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr state_status_pub_;
    
    rclcpp::TimerBase::SharedPtr timer_;
};

} // namespace tron_ibis_opsm

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<tron_ibis_opsm::OPSMNode>());
    rclcpp::shutdown();
    return 0;
}