from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='websocket_tron_client',
            executable='websocket_tron_client',
            name='websocket_tron_client',
            output='screen',
            parameters=[{
                'robot_serial': 'WF_TRON1A_383',
                'websocket_uri': 'ws://10.192.1.2:5000'
            }]
        )
    ])