#!/usr/bin/env python3

# Written by Ivan Shevtsov <ishevtsov0108@gmail.com>, October 2023


import os

from ament_index_python.packages import get_package_share_directory

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node



def generate_launch_description():
    pkg_dir      = get_package_share_directory("tb2_nav")
    config_dir = '/home/ros/workspace/src/tb2_nav/config'

    use_sim_time = LaunchConfiguration('use_sim_time')
    declare_use_sim_time_cmd = DeclareLaunchArgument(
        'use_sim_time',
        default_value='False',
        description='Use simulation (Gazebo) clock if true')



    # FOR QUALIFICATION BAG ==========================================
    # crop_node =  Node(
    #     package='pcl_ros',
    #     executable='filter_crop_box_node',
    #     name='filter_crop_box_node',
    #     remappings=[
    #         ('input', '/points'),
    #         ('output', '/points_cropped')
    #     ],
    #     parameters=[{
    #         'min_x': -0.3,
    #         'max_x':  0.3,
    #         'min_y': -0.3,
    #         'max_y':  0.3,
    #         'min_z': -10.0,
    #         'max_z':  10.0,
    #         'negative': True,
    #         'keep_organized': False,
    #         'input_frame': '',
    #         'output_frame': ''
    #     }]
    # )

    # z_filter = Node(
    #     package='pcl_ros',
    #     executable='filter_passthrough_node',
    #     name='filter_z',
    #     remappings=[('input', '/points_cropped'), ('output', '/points_filtered')],
    #     parameters=[{
    #         'filter_field_name': 'z',
    #         'filter_limit_min': 0.0,
    #         'filter_limit_max': 0.26,
    #         'filter_limit_negative': False
    #     }]
    # )
    # ==================================================================


    # FOR SIMUALTION ONLY
    crop_node =  Node(
        package='pcl_ros',
        executable='filter_crop_box_node',
        name='filter_crop_box_node',
        remappings=[
            ('input', '/points'),
            ('output', '/points_cropped')
        ],
        parameters=[{
            'min_x': -0.19,
            'max_x':  0.19,
            'min_y': -0.19,
            'max_y':  0.19,
            'min_z': -10.0,
            'max_z':  10.0,
            'negative': True,
            'keep_organized': False,
            'input_frame': '',
            'output_frame': ''
        }]
    )

    z_filter = Node(
        package='pcl_ros',
        executable='filter_passthrough_node',
        name='filter_z',
        remappings=[('input', '/points_cropped'), ('output', '/points_filtered')],
        parameters=[{
            'filter_field_name': 'z',
            'filter_limit_min': -0.37,
            'filter_limit_max': 0.0,
            'filter_limit_negative': False
        }]
    )
    #  ======================

    fastlio_config = config_dir + '/fastlio.yaml'
    fastlio = Node(
        package='fast_lio',
        executable='fastlio_mapping',
        parameters=[fastlio_config, {'use_sim_time': use_sim_time}],
        output='screen',
        remappings=[('/Odometry', '/odom')]
    )

    octomap_params = config_dir + '/octomap_params.yaml'
    octomapNode = Node(
            package='octomap_server',
            executable='octomap_server_node',
            name='octomap_server',
            parameters=[octomap_params],
            remappings=[('cloud_in', '/cloud_registered')]
        )

    ld = LaunchDescription()
    ld.add_action(declare_use_sim_time_cmd)
    ld.add_action(crop_node)
    ld.add_action(z_filter)
    ld.add_action(fastlio)
    ld.add_action(octomapNode)

    return ld
