from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, SetEnvironmentVariable, IncludeLaunchDescription
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare

def generate_launch_description():

    perception_launch = IncludeLaunchDescription(
        PathJoinSubstitution([
            FindPackageShare('bereg_nav'),
            'launch',
            'pc_to_laser.launch.py'
        ])
    )
    
    # slam_toolbox
    slam_toolbox_node = Node(
        package='slam_toolbox',
        executable='async_slam_toolbox_node',
        name='slam_toolbox',
        output='screen',
        parameters=[PathJoinSubstitution([
            FindPackageShare('bereg_nav'),
            'config',
            'slam_toolbox_params.yaml'
        ])]
    )
    
    # Nav2
    nav2_launch = IncludeLaunchDescription(
        PathJoinSubstitution([
            FindPackageShare('nav2_bringup'),
            'launch',
            'navigation_launch.py'
        ]),
        launch_arguments={
            'params_file': PathJoinSubstitution([
                FindPackageShare('bereg_nav'),
                'config', 
                'nav2_params.yaml'
            ])
        }.items()
    )
    
    return LaunchDescription([
        perception_launch,
        slam_toolbox_node,
        nav2_launch,
    ])