import os

from ament_index_python.packages import get_package_share_directory

from launch import LaunchDescription
from launch.substitutions import LaunchConfiguration
from launch.actions import DeclareLaunchArgument
from launch_ros.actions import Node

import xacro

def generate_launch_description():
    use_sim_time = LaunchConfiguration('use_sim_time')

    pkg_path = os.path.join(get_package_share_directory('tb2_sim'))
    xacro_file_tb2 = os.path.join(pkg_path, 'description_tb2', 'robot.urdf.xacro')
    robot_description_config_tb2 = xacro.process_file(xacro_file_tb2)

    params_tb2 = {
        'robot_description': robot_description_config_tb2.toxml(),
        'use_sim_time': use_sim_time
    }

    node_robot_state_publisher_tb2 = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        output='screen',
        parameters=[params_tb2],
        namespace=''
    )

    node_static_tf_laser = Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        name='static_tf_lidar',
        arguments=['0', '0', '0', '0', '0', '0', 'laser_frame', 'tb2/base_link/gpu_lidar'],
        output='screen'
    )

    node_static_tf_imu = Node(
        package='tf2_ros',
        name='static_tf_imu',
        executable='static_transform_publisher',
        arguments=['0', '0', '0', '0', '0', '0', 'laser_frame', 'tb2/base_link/imu_sensor'],
        output='screen'
    )

    return LaunchDescription([
        DeclareLaunchArgument(
            'use_sim_time',
            default_value='true',
            description='Use sim time if true'
        ),
        node_robot_state_publisher_tb2,
        node_static_tf_laser,
        node_static_tf_imu
    ])
