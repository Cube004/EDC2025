"""
Launch file for vision_measurement_gui using component container for intra-process communication.
This enables zero-copy message passing between nodes in the same process.
"""

import os
import launch
from ament_index_python.packages import get_package_share_directory
from launch.actions import DeclareLaunchArgument, SetEnvironmentVariable
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import ComposableNodeContainer
from launch_ros.descriptions import ComposableNode


def generate_launch_description():
    """Generate launch description with component nodes."""
    
    # Get the package directories
    gui_pkg_dir = get_package_share_directory("vision_measurement_gui")
    camera_pkg_dir = get_package_share_directory("hik_camera_ros2_driver")
    
    # Launch configurations
    gui_params_file = LaunchConfiguration("gui_params_file")
    camera_params_file = LaunchConfiguration("camera_params_file")
    log_level = LaunchConfiguration("log_level")
    
    # Set environment variables for better logging
    stdout_linebuf_envvar = SetEnvironmentVariable(
        "RCUTILS_LOGGING_BUFFERED_STREAM", "1"
    )
    colorized_output_envvar = SetEnvironmentVariable(
        "RCUTILS_COLORIZED_OUTPUT", "1"
    )
    
    # Declare launch arguments
    declare_gui_params_file_cmd = DeclareLaunchArgument(
        "gui_params_file",
        default_value=os.path.join(gui_pkg_dir, "config", "params.yaml"),
        description="Path to the GUI parameters file"
    )
    
    declare_camera_params_file_cmd = DeclareLaunchArgument(
        "camera_params_file",
        default_value=os.path.join(camera_pkg_dir, "config", "params.yaml"),
        description="Path to the camera parameters file"
    )
    
    declare_log_level_cmd = DeclareLaunchArgument(
        "log_level",
        default_value="info",
        description="Log level (debug, info, warn, error, fatal)"
    )
    
    
    # Define the container that will run the components
    container = ComposableNodeContainer(
        name='vision_measurement_container',
        namespace='',
        package='rclcpp_components',
        executable='component_container',
        composable_node_descriptions=[
            # Vision Measurement GUI Component
            ComposableNode(
                package='vision_measurement_gui',
                plugin='vision_measurement_gui::VisionMeasurementGuiComponent',
                name='vision_measurement_gui_node',
                parameters=[
                    gui_params_file,
                    {'use_intra_process_comms': True}
                ],
                extra_arguments=[
                    {'use_intra_process_comms': True}
                ],
            ),
            # Hik Camera Driver Component
            ComposableNode(
                package='hik_camera_ros2_driver',
                plugin='hik_camera_ros2_driver::HikCameraRos2DriverNode',
                name='hik_camera_ros2_driver',
                parameters=[
                    camera_params_file,
                    {'use_intra_process_comms': True}
                ],
                extra_arguments=[
                    {'use_intra_process_comms': True}
                ],
            ),
        ],
        output='screen',
        arguments=['--ros-args', '--log-level', log_level],
    )
    
    # Create the launch description
    ld = launch.LaunchDescription()
    
    # Add environment variables
    ld.add_action(stdout_linebuf_envvar)
    ld.add_action(colorized_output_envvar)
    
    # Add launch arguments
    ld.add_action(declare_gui_params_file_cmd)
    ld.add_action(declare_camera_params_file_cmd)
    ld.add_action(declare_log_level_cmd)
    
    # Add the container
    ld.add_action(container)
    
    return ld
