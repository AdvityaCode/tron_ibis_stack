#!/usr/bin/env python3

import rclpy # handles ros2 functionality
from rclpy.node import Node
from sensor_msgs.msg import Joy
from std_msgs.msg import String
from geometry_msgs.msg import Twist

class JoyRobotBridge(Node): # creating a class that inherits from Node
    def __init__(self):
        super().__init__('joy_robot_bridge')
        
        # Subscribe to joy node
        self.joy_sub = self.create_subscription(
            Joy,
            'joy',
            self.joy_callback,
            10)

        # Subscribe to opsm state
        self.opsm_sub = self.create_subscription(
            String,
            '/tron_ibis/opsm/state',
            self.opsm_callback,
            10)

        # Publisher for robot commands
        self.command_pub = self.create_publisher(String, '/tron_ibis/state_cmd', 10)

        # Publisher for twist commands (movement)
        self.twist_pub = self.create_publisher(Twist, '/tron_ibis/joy/cmd_vel', 10)

        # Publisher to the opsm
        self.state_pub = self.create_publisher(String, '/tron_ibis/opsm/request_state', 10)
        
        # Store the last button states to detect button presses (not holds)
        self.last_buttons = []
        
        # Movement parameters
        self.declare_parameter('linear_speed', 0.3)
        self.declare_parameter('angular_speed', 0.5)
        
        self.linear_speed = self.get_parameter('linear_speed').value
        self.angular_speed = self.get_parameter('angular_speed').value
        
        self.get_logger().info('Joy Robot Bridge initialized')
        self.get_logger().info(f'Linear speed: {self.linear_speed} m/s')
        self.get_logger().info(f'Angular speed: {self.angular_speed} rad/s')
        self.get_logger().info('Ready to receive joystick commands!')
    
    def joy_callback(self, msg):
        """Handle joystick messages"""
        # Xbox controller button indices (based on your output):
        # Button 0: A
        # Button 1: B  
        # Button 2: X
        # Button 3: Y
        # Button 4: LB (Left Bumper)
        # Button 5: RB (Right Bumper)
        # Button 6: Back/Select
        # Button 7: Start
        # Button 8: Xbox button
        # Button 9: Left stick click
        # Button 10: Right stick click
        
        # Detect button presses (transition from 0 to 1)
        for i, button_state in enumerate(msg.buttons):
            if i < len(self.last_buttons):
                if button_state == 1 and self.last_buttons[i] == 0:
                    self.handle_button_press(i)
        
        # Handle joystick movements for robot control
        self.handle_movement(msg.axes)
        
        # Handle D-pad for height control
        self.handle_dpad(msg.axes)
        
        # Update last button states
        self.last_buttons = list(msg.buttons)
    
    def handle_button_press(self, button_index):
        """Handle individual button presses and send commands"""
        command_msg = String()
        
        # Map buttons to robot commands matching your C++ code
        if button_index == 0:  # A button
            command_msg.data = 'stand'
            self.get_logger().info('A pressed: Sending STAND command')
            
        elif button_index == 1:  # B button
            command_msg.data = 'sit'
            self.get_logger().info('B pressed: Sending SIT command')
            
        elif button_index == 2:  # X button
            command_msg.data = 'walk'
            self.get_logger().info('X pressed: Sending WALK command')
            
        elif button_index == 3:  # Y button
            command_msg.data = 'stop'
            self.get_logger().info('Y pressed: Sending STOP command')

        elif button_index == 4:  # LB - Increase height
            command_msg.data = 'height_increase'
            self.get_logger().info('LB pressed: Increasing robot height')

        elif button_index == 5:  # RB - Decrease height
            command_msg.data = 'height_decrease'
            self.get_logger().info('RB pressed: Decreasing robot height')    
                    
        elif button_index == 6:  # Back button
            command_msg.data = 'stop'
            self.get_logger().info('Back pressed: Emergency STOP')
            
        elif button_index == 7:  # Start button - Light toggle
            command_msg.data = 'light_on'
            self.get_logger().info('Start pressed: Toggling lights')
            
        else:
            self.get_logger().debug(f'Unmapped button {button_index} pressed')
            return

        # Publish to websocket bridge and OPSM state machine
        self.command_pub.publish(command_msg)
        self.state_pub.publish(command_msg)
    
    def handle_dpad(self, axes):
        """Handle D-pad for height control"""
        # D-pad is on axes 6 and 7
        if len(axes) >= 8:
            dpad_vertical = axes[7]  # Up/Down on D-pad
            
            # D-pad up pressed (value = 1.0)
            if dpad_vertical > 0.5:
                command_msg = String()
                command_msg.data = 'height_increase'
                self.command_pub.publish(command_msg)
                self.get_logger().info('D-pad UP: Increasing height')
            
            # D-pad down pressed (value = -1.0)
            elif dpad_vertical < -0.5:
                command_msg = String()
                command_msg.data = 'height_decrease'
                self.command_pub.publish(command_msg)
                self.get_logger().info('D-pad DOWN: Decreasing height')
    
    def handle_movement(self, axes):
        """Handle joystick axes for movement control"""
        # Xbox controller axes (based on your output):
        # Axis 0: Left stick horizontal (-1.0 left, +1.0 right)
        # Axis 1: Left stick vertical (-1.0 up, +1.0 down)
        # Axis 2: Left trigger (1.0 at rest, -1.0 fully pressed)
        # Axis 3: Right stick horizontal
        # Axis 4: Right stick vertical  
        # Axis 5: Right trigger (1.0 at rest, -1.0 fully pressed)
        # Axis 6: D-pad horizontal
        # Axis 7: D-pad vertical
        
        if len(axes) < 2:
            return
        
        # Use left stick for movement control
        left_horizontal = axes[0]  # Strafe left/right
        left_vertical = axes[1]   # Forward/backward (inverted for intuitive control)
        
        # Deadzone to prevent drift
        deadzone = 0.15
        
        if abs(left_horizontal) < deadzone:
            left_horizontal = 0.0
        if abs(left_vertical) < deadzone:
            left_vertical = 0.0
        
        # Only publish if there's significant movement
        if abs(left_horizontal) > 0.01 or abs(left_vertical) > 0.01:
            twist = Twist()
            twist.linear.x = left_vertical * self.linear_speed
            twist.linear.y = left_horizontal * self.linear_speed
            twist.angular.z = 0.0
            
            self.twist_pub.publish(twist)
        
        # Use right stick for rotation if available
        if len(axes) >= 4:
            right_horizontal = axes[3]
            
            if abs(right_horizontal) < deadzone:
                right_horizontal = 0.0
            
            if abs(right_horizontal) > 0.01:
                twist = Twist()
                twist.linear.x = 0.0
                twist.linear.y = 0.0
                twist.angular.z = right_horizontal * self.angular_speed
                
                self.twist_pub.publish(twist)

    def opsm_callback(self, msg):
        """Receive current OPSM state from the opsm node."""
        self.get_logger().debug(f'OPSM state: {msg.data}')


def main(args=None):
    rclpy.init(args=args)
    
    bridge = JoyRobotBridge()
    
    try:
        rclpy.spin(bridge)
    except KeyboardInterrupt:
        pass
    finally:
        bridge.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()