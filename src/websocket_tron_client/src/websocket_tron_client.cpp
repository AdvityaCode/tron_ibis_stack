#include <iostream>
#include <atomic>
#include <string>
#include <thread>
#include <chrono>
#include <websocketpp/client.hpp>
#include <websocketpp/config/asio.hpp> 
#include <nlohmann/json.hpp>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>

// including for the ROS implementation
#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>
#include <geometry_msgs/msg/twist.hpp>

using json = nlohmann::json;
using websocketpp::client;
using websocketpp::connection_hdl;

// robot's actual serial number (SN)
static std::string ACCID = "WF_TRON1A_383";

// WebSocket client instance
static client<websocketpp::config::asio> ws_client;

// Atomic flag for graceful exit
static std::atomic<bool> should_exit(false);

// Connection handle for sending messages
static connection_hdl current_hdl;

// global ROS objects
static rclcpp::Node::SharedPtr ros_node;
static rclcpp::Publisher<std_msgs::msg::String>::SharedPtr telemetry_pub;

// Forward declarations for ROS callbacks
void command_callback(const std_msgs::msg::String::SharedPtr msg);
void twist_callback(const geometry_msgs::msg::Twist::SharedPtr msg);

// Generate dynamic GUID
static std::string generate_guid() {
    boost::uuids::random_generator gen;
    boost::uuids::uuid u = gen();
    return boost::uuids::to_string(u);
}

// Send WebSocket request with title and data
static void send_request(const std::string& title, const json& data = json::object()) {
    json message;
    
    message["accid"] = ACCID;
    message["title"] = title;
    message["timestamp"] = std::chrono::duration_cast<std::chrono::milliseconds>(
                                std::chrono::system_clock::now().time_since_epoch()).count();
    message["guid"] = generate_guid();
    message["data"] = data;

    std::string message_str = message.dump();
    
    ws_client.send(current_hdl, message_str, websocketpp::frame::opcode::text);
}

// WebSocket open callback
static void on_open(connection_hdl hdl) {
    std::cout << "Connecteddd" << std::endl;
    current_hdl = hdl;
}

// WebSocket message callback - FIXED: Uncommented
static void on_message(
    connection_hdl,
    client<websocketpp::config::asio>::message_ptr msg) {

    // Publish raw telemetry to ROS
    if (telemetry_pub) {
        std_msgs::msg::String ros_msg;
        ros_msg.data = msg->get_payload();
        telemetry_pub->publish(ros_msg);
    }

    // Optional: print to terminal for debugging
    // std::cout << "[ROBOT] " << msg->get_payload() << std::endl;
}

// WebSocket close callback
static void on_close(connection_hdl) {
    std::cout << "Connection closed." << std::endl;
}

// ROS2 callback implementations
void command_callback(const std_msgs::msg::String::SharedPtr msg) {
    const auto& cmd = msg->data;

    if (cmd == "stand") send_request("request_stand_mode");
    else if (cmd == "walk") send_request("request_walk_mode");
    else if (cmd == "sit") send_request("request_sitdown");
    else if (cmd == "stop") send_request("request_emgy_stop");
    else if (cmd == "height_increase") send_request("request_base_height", {{"direction", 1}});
    else if (cmd == "height_decrease") send_request("request_base_height", {{"direction", -1}});
    else if (cmd == "light_white")  send_request("request_light_effect", {{"effect", 7}});
    else if (cmd == "light_yellow") send_request("request_light_effect", {{"effect", 6}});
    else if (cmd == "light_red")    send_request("request_light_effect", {{"effect", 1}});
    else if (cmd == "light_green")  send_request("request_light_effect", {{"effect", 2}});
    else if (cmd == "light_blue")   send_request("request_light_effect", {{"effect", 3}});
    else if (cmd == "light_cyan")   send_request("request_light_effect", {{"effect", 4}});
    else if (cmd == "light_purple") send_request("request_light_effect", {{"effect", 5}});
    
    RCLCPP_INFO(ros_node->get_logger(), "Received command: %s", cmd.c_str());
}

void twist_callback(const geometry_msgs::msg::Twist::SharedPtr msg) {
    send_request("request_twist", {
        {"x", msg->linear.x},
        {"y", msg->linear.y},
        {"z", msg->angular.z}
    });
    
    RCLCPP_INFO(ros_node->get_logger(), "Received twist: x=%.2f, y=%.2f, z=%.2f", 
                msg->linear.x, msg->linear.y, msg->angular.z);
}

int main(int argc, char** argv) {
    // Initialize ROS 2
    rclcpp::init(argc, argv);
    ros_node = rclcpp::Node::make_shared("websocket_client");
    RCLCPP_INFO(ros_node->get_logger(), "websocket_client node started");

    // Create publisher1: /robot/telemetry to the tron
    telemetry_pub =
        ros_node->create_publisher<std_msgs::msg::String>(
            "/robot/telemetry", 10);

    // Create publisher2: to the opsm battery
    telemetry_pub =
        ros_node->create_publisher<std_msgs::msg::String>(
            "/tron_ibis/status/battery", 10);

    // Create publisher1: to the opsm heartbeat
    telemetry_pub =
        ros_node->create_publisher<std_msgs::msg::String>(
            "/robot/status/heartbeat", 10);


    // Create subscriptions
    auto cmd_sub =
        ros_node->create_subscription<std_msgs::msg::String>(
            "/tron_ibis/state_cmd", 10, command_callback);

    auto twist_sub =
        ros_node->create_subscription<geometry_msgs::msg::Twist>(
            "/tron_ibis/joy/cmd_vel", 10, twist_callback);

    // Start WebSocket in separate thread
    std::thread ws_thread([](){
        ws_client.init_asio();

        // Disable all websocketpp logging
        ws_client.clear_access_channels(websocketpp::log::alevel::all);
        ws_client.clear_error_channels(websocketpp::log::elevel::all);

        ws_client.set_open_handler(&on_open);
        ws_client.set_message_handler(&on_message);
        ws_client.set_close_handler(&on_close);

        std::string server_uri = "ws://10.192.1.2:5000";

        websocketpp::lib::error_code ec;
        auto con = ws_client.get_connection(server_uri, ec);
        if (ec) {
            std::cerr << "WS error: " << ec.message() << std::endl;
            return;
        }

        ws_client.connect(con);
        ws_client.run();
    });

    // Spin ROS
    std::cout << "Initializing ROS node..." << std::endl;
    RCLCPP_INFO(ros_node->get_logger(), "Starting ROS2 spin...");
    rclcpp::executors::MultiThreadedExecutor exec;
    exec.add_node(ros_node);
    exec.spin();
    
    // Shutdown
    std::cout << "Shutting down..." << std::endl;
    should_exit = true;
    ws_thread.join();
    rclcpp::shutdown();
    return 0;
}