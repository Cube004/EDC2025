import os

from chardet import detect

from ament_index_python.packages import get_package_share_directory, get_package_prefix
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    from launch_ros.descriptions import ComposableNode
    from launch_ros.actions import ComposableNodeContainer, Node, SetParameter, PushRosNamespace
    from launch.actions import TimerAction, Shutdown

    params_file = os.path.join(
        get_package_share_directory('detect_cpp'), 'config', 'params.yaml')
    def get_params(name):
        return os.path.join(get_package_share_directory(name), 'config', 'params.yaml')

    # 使用intra cmmunication提高图像的传输速度
    def get_camera_detector_container(*nodes):
        nodes_list = list(nodes)
        container = ComposableNodeContainer(
            name='camera_detector_container',
            package='rclcpp_components',
            executable='component_container_mt',
            namespace='',
            composable_node_descriptions=nodes_list,
            output='both',
            emulate_tty=True,
            ros_arguments=['--ros-args', ],
        )
        return TimerAction(
            period=2.0,
            actions=[container],
        )

    Node(
            package='hik_camera',
            executable='hik_camera_node',
            output='screen',
            emulate_tty=True,
            parameters=[LaunchConfiguration('params_file'), {
                'camera_info_url': LaunchConfiguration('camera_info_url'),
                'use_sensor_data_qos': LaunchConfiguration('use_sensor_data_qos'),
            }],
        )
    hik_cam  = ComposableNode(
                package='hik_camera_ros2_driver',
                plugin='hik_camera_ros2_driver::HikCameraRos2DriverNode',
                name='hik_camera_ros2_driver',
                parameters=[get_params('hik_camera_ros2_driver')],
                extra_arguments=[{'use_intra_process_comms': True}]
            )

    # usb_cam  = ComposableNode(
    #             package='usb_cam',
    #             plugin='usb_cam::USBCamNode',
    #             name='usb_cam',
    #             parameters=[get_params('usb_cam')],
    #             extra_arguments=[{'use_intra_process_comms': True}]
    #         )
    
    detect_cpp  = ComposableNode(
                package='detect_cpp',
                plugin='detect_cpp::DetectNode',
                name='detect_cpp',
                parameters=[get_params('detect_cpp')],
                extra_arguments=[{'use_intra_process_comms': True}]
            )
    
    vision_gui = ComposableNode(
                package='vision_measurement_gui',
                plugin='vision_measurement_gui::VisionMeasurementGuiComponent',
                name='vision_measurement_gui_node',
                parameters=[
                    get_params('vision_measurement_gui')
                ],
                extra_arguments=[
                    {'use_intra_process_comms': True}
                ])
    
    serial_interface_node = Node(
        package='serial_interface',
        executable='serial_interface_node',
        name='serial_interface_node',
        output='screen',
        parameters=[
            {
            'serial_port': '/dev/ttyUSB0',
            'baud_rate': 115200
            }
        ]
    )
    delay_serial = TimerAction(
            period=2.0,
            actions=[serial_interface_node],
        )
    
    # Define all launch entities
    return LaunchDescription([
        # get_camera_detector_container(usb_cam, detect_cpp)
        get_camera_detector_container(hik_cam, detect_cpp, vision_gui),
        delay_serial
    ])
