cmake_minimum_required(VERSION 3.8)
project(vision_measurement_gui)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# C++17 is required for std::optional
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(image_transport REQUIRED)
find_package(OpenCV REQUIRED)
find_package(edc_interfaces REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(yaml-cpp REQUIRED)

# Find Qt5
find_package(Qt5 REQUIRED COMPONENTS Core Widgets)

# Enable automoc for Qt
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Include directories
include_directories(
  include
  ${Qt5Core_INCLUDE_DIRS}
  ${Qt5Widgets_INCLUDE_DIRS}
  ${OpenCV_INCLUDE_DIRS}
)

# Source files
set(SOURCES
  src/main_window_class.cpp
  src/vision_measurement_gui_component.cpp
)

# Header files
set(HEADERS
  include/vision_measurement_gui/main_window_class.hpp
  include/vision_measurement_gui/main_window_ui.hpp
  include/vision_measurement_gui/input_keyboard_ui.hpp
)

# Create shared library for the component
add_library(vision_measurement_gui_component SHARED
  ${SOURCES}
  ${HEADERS}
)

# Set target properties
set_target_properties(vision_measurement_gui_component PROPERTIES
  POSITION_INDEPENDENT_CODE ON
)

# Link libraries for component
target_link_libraries(vision_measurement_gui_component
  Qt5::Core
  Qt5::Widgets
  ${OpenCV_LIBS}
  yaml-cpp
)

# ROS2 dependencies for component
ament_target_dependencies(vision_measurement_gui_component
  rclcpp
  rclcpp_components
  std_msgs
  sensor_msgs
  cv_bridge
  image_transport
  edc_interfaces
  ament_index_cpp
)

# Register the component
rclcpp_components_register_nodes(vision_measurement_gui_component 
  "vision_measurement_gui::VisionMeasurementGuiComponent"
)

# Install component library
install(TARGETS
  vision_measurement_gui_component
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

# Install launch files
install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}
)

# Install config files
install(DIRECTORY
  config
  DESTINATION share/${PROJECT_NAME}
)

# Export dependencies
ament_export_dependencies(
  rclcpp
  rclcpp_components
  std_msgs
  sensor_msgs
  cv_bridge
  image_transport
  OpenCV
  edc_interfaces
)

# Export libraries
ament_export_libraries(vision_measurement_gui_component)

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
