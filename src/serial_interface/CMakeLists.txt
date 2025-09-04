cmake_minimum_required(VERSION 3.8)
project(serial_interface)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(edc_interfaces REQUIRED)
find_package(rosidl_default_generators REQUIRED)


# 查找Boost库
find_package(Boost REQUIRED COMPONENTS system thread)

# 添加包含目录
include_directories(
  include
  ${Boost_INCLUDE_DIRS}
)

# 添加可执行文件
add_executable(serial_interface_node src/main.cpp)

# 添加依赖
ament_target_dependencies(serial_interface_node
  rclcpp
  std_msgs
  edc_interfaces
)

# 链接库
target_link_libraries(serial_interface_node
  ${Boost_LIBRARIES}
)


# 安装可执行文件
install(TARGETS
  serial_interface_node
  DESTINATION lib/${PROJECT_NAME}
)

# 安装头文件
install(DIRECTORY include/
  DESTINATION include
)

# 安装启动文件
install(DIRECTORY launch/
  DESTINATION share/${PROJECT_NAME}/launch
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
