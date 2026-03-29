cmake_minimum_required(VERSION 3.8)
project(websocket_tron_client)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(OpenSSL REQUIRED)

# Add executable
add_executable(websocket_tron_client src/websocket_tron_client.cpp)

ament_target_dependencies(websocket_tron_client 
  rclcpp 
  std_msgs 
  geometry_msgs
)

# Link additional libraries
target_link_libraries(websocket_tron_client 
  pthread 
  boost_system
  OpenSSL::SSL
  OpenSSL::Crypto
)

# Install executable
install(TARGETS
  websocket_tron_client
  DESTINATION lib/${PROJECT_NAME}
)

# Install launch files
install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
  FILES_MATCHING PATTERN "*.py"
)

# Install config files
install(DIRECTORY config
  DESTINATION share/${PROJECT_NAME}
  FILES_MATCHING PATTERN "*.yaml"
)

ament_package()