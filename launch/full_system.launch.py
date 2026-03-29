from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
    return LaunchDescription([
        
        # 1. Joy Node (Xbox controller driver)
        Node(
            package='joy',
            executable='joy_node',
            name='joy_node',
            parameters=[{
                'dev': '/dev/input/js0',
                'deadzone': 0.12,
                'autorepeat_rate': 20.0,
            }],
            output='screen'
        ),
        
        # 2. Joy Bridge
        Node(
            package='tron_ibis_joy_robot_bridge',
            executable='joy_robot_bridge',
            name='joy_robot_bridge',
            output='screen',
        ),
        
        # 3. Websocket TRON Client
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource([
                os.path.join(
                    get_package_share_directory('websocket_tron_client'),
                    'launch',
                    'websocket_tron_client.launch.py'
                )
            ])
        ),
        
        # 4. OPSM 
        # Node(
        #     package='tron_ibis_state_machine',
        #     executable='opsm_node',
        #     name='opsm_node',
        #     output='screen',
        # )
        
    ])