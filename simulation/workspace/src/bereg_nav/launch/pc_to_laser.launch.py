#!/usr/bin/env python3

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, SetEnvironmentVariable
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    config_file = LaunchConfiguration('config_file')
    
    declare_config_file_arg = DeclareLaunchArgument(
        'config_file',
        default_value=PathJoinSubstitution([
            FindPackageShare('fast_lio'),
            'config',
            'mid360.yaml'
        ]),
        description='Path to the FAST-LIO configuration file'
    )
    
    static_transform_base_link = Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        name='base_link_to_body',
        arguments=['0', '0', '0', '0', '0', '0', '1', 'base_link', 'body']
    )
    
    # PointCloud to LaserScan node
    pointcloud_to_laserscan_node = Node(
        package='pointcloud_to_laserscan',
        executable='pointcloud_to_laserscan_node',
        name='pointcloud_to_laserscan',
        parameters=[{
            'target_frame': 'body',
            'transform_tolerance': 0.01,
            'min_height': -1.0,
            'max_height': 2.0,
            'angle_min': -3.14159,
            'angle_max': 3.14159,
            'angle_increment': 0.0087,  # 0.5 degree
            'scan_time': 0.1,
            'range_min': 0.5,
            'range_max': 40.0,
            'use_inf': True,
            'inf_epsilon': 1.0,
            'qos_overrides./scan.publisher.reliability': 'reliable',
            'qos_overrides./scan.publisher.durability': 'volatile',
            'qos_overrides./scan.publisher.depth': 10,
        }],
        remappings=[
            ('cloud_in', '/registered_cloud'), # cloud_in - сюда пишем PointCLoud2
            ('scan', '/scan') # scan - выходной топик /scan для slam toolbox
        ]
    )
    
    return LaunchDescription([
        declare_config_file_arg,
        static_transform_base_link,
        pointcloud_to_laserscan_node,
    ])