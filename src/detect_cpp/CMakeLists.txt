cmake_minimum_required(VERSION 3.10)
project(detect_cpp)

## Use C++14
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

## By adding -Wall and -Werror, the compiler does not ignore warnings anymore,
## enforcing cleaner code.
# add_definitions(-Wall -Werror)
# add_definitions(-O3)


## Export compile commands for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#######################
## Find dependencies ##
#######################

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${PROJECT_SOURCE_DIR}/cmake_modules)


find_package(ament_cmake_auto REQUIRED)
ament_auto_find_build_dependencies()

# Explicitly find edc_interfaces package
find_package(edc_interfaces REQUIRED)

find_package(OpenCV REQUIRED)


###########
## Build ##
###########

ament_auto_add_library(${PROJECT_NAME} SHARED
  DIRECTORY src
)

target_include_directories(${PROJECT_NAME} PUBLIC
${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} 
${OpenCV_LIBS}
)

# Ensure the package is linked against the edc_interfaces
ament_target_dependencies(${PROJECT_NAME}
  edc_interfaces
)


rclcpp_components_register_node(${PROJECT_NAME}
  PLUGIN detect_cpp::DetectNode
  EXECUTABLE detect_cpp_node
)


#############
## Install ##
#############

ament_auto_package(
  INSTALL_TO_SHARE
  config
  launch
)
