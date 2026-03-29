from setuptools import setup

package_name = 'tron_ibis_joy_robot_bridge'

setup(
    name=package_name,
    version='0.0.0',
    packages=[package_name],
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='crest',
    maintainer_email='advitya@crestrobotics.co',
    description='Joystick to robot command bridge',
    license='Apache-2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'joy_robot_bridge = tron_ibis_joy_robot_bridge.joy_robot_bridge:main',
        ],
    },
)
