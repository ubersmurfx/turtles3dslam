import os

from ament_index_python.packages import get_package_share_directory

from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource

from launch_ros.actions import Node
import math

def generate_launch_description():

    package_name = 'tb2_sim'
    package_dir = get_package_share_directory(package_name)
    ros_gz_sim = get_package_share_directory('ros_gz_sim')

    world_path = os.path.join(
        package_dir,
        'worlds',
        'maze.world'
    )

    bridge_params = os.path.join(
    get_package_share_directory('tb2_sim'),
        'params',
        'tb2_bridge.yaml'
    )

    rsp = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            [os.path.join(package_dir, 'launch', 'rsp.launch.py')]
        ),
        launch_arguments={'use_sim_time': 'true'}.items()
    )

    gz_sim = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            [os.path.join(ros_gz_sim, 'launch', 'gz_sim.launch.py')]),
            launch_arguments={'gz_args': ['-r -s -v2 ', world_path], 'on_exit_shutdown': 'true'}.items()
    )

    spawn_entity_tb2 = Node(package='ros_gz_sim', executable='create',
                        arguments=['-topic', 'robot_description',
                                   '-entity', 'tb2',
                                   '-x', '-0.34',
                                   '-y', '-0.18',
                                   '-z', '0.23'],
                        output='screen',
                        namespace='',
                        )

    gzclient_cmd = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            [os.path.join(ros_gz_sim, 'launch', 'gz_sim.launch.py')]),
        launch_arguments={'gz_args': '-g -v2 ', 'on_exit_shutdown': 'true'}.items()
        )

    start_gazebo_ros_bridge_cmd = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        arguments=[
            '--ros-args',
            '-p',
            f'config_file:={bridge_params}',
        ],
        output='screen',
    )

    body_base_FP_tf = Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        name='static_transform_publisher_livox',
        arguments=['0', '0', '0', '0', '0', '0', 'body', 'base_link'],
        output='screen'
    )

    body_livox_tf = Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        name='static_tf_lidar',
        arguments=['0', '0', '0', '0', '0', '0', 'body', 'livox'],
        output='screen'
    )

    camera_init_odom_tf = Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        name='static_tf_lidar',
        arguments=['0', '0', '0', '0', '0', '0', 'odom', 'camera_init'],
        output='screen'
    )

    joint_state_publisher = Node(
        package='joint_state_publisher',
        executable='joint_state_publisher',
        name='joint_state_publisher',
        parameters=[{'use_sim_time': True}],
        output='screen'
    )

    return LaunchDescription([
        rsp,
        gzclient_cmd,
        gz_sim,
        body_livox_tf,
        camera_init_odom_tf,
        spawn_entity_tb2,
        start_gazebo_ros_bridge_cmd,
        body_base_FP_tf,
        joint_state_publisher
    ])
