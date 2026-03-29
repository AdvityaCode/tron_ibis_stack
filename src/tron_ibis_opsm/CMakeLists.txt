cmake_minimum_required(VERSION 3.8)
project(tron_ibis_opsm)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(crest_state_machine REQUIRED)

add_executable(opsm_node
  src/opsm_node.cpp
  src/states/start_up.cpp
  src/states/stand_idle.cpp
  src/states/sit.cpp
  src/states/fault_hold.cpp
  src/states/error_shutdown.cpp
  src/states/clean_shutdown.cpp
  src/states/teleop_walk.cpp
  src/states/teleop_map.cpp
  src/states/autonomous_nav.cpp
  src/states/arm_control.cpp
)

target_include_directories(opsm_node
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(opsm_node
  crest_state_machine::crest_state_machine
)

ament_target_dependencies(opsm_node
  rclcpp
  std_msgs
  geometry_msgs
)

install(TARGETS opsm_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()