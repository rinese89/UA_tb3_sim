cmake_minimum_required(VERSION 3.8)
project(me_drone_pkg)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)

find_package(px4_msgs REQUIRED)
find_package(tf2_msgs REQUIRED)
find_package(geometry_msgs)
find_package(tf2_ros REQUIRED)

add_executable(offboard_control src/offboard_control.cpp)
ament_target_dependencies(offboard_control rclcpp px4_msgs)

add_executable(cmd_move_drone src/cmd_move_drone.cpp)
ament_target_dependencies(cmd_move_drone rclcpp px4_msgs)

add_executable(drone_odom_broadcaster src/drone_odom_broadcaster.cpp)
ament_target_dependencies(drone_odom_broadcaster rclcpp px4_msgs tf2_msgs tf2_ros geometry_msgs tf2)

install(TARGETS
  offboard_control
  cmd_move_drone
  drone_odom_broadcaster
  DESTINATION lib/${PROJECT_NAME})

ament_package()
