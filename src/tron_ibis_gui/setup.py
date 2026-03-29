from setuptools import setup

package_name = 'tron_ibis_gui'

setup(
    name=package_name,
    version='0.0.0',
    packages=[package_name],
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        ('share/' + package_name + '/images', ['images/crest_logo.png']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='crest',
    maintainer_email='advitya@crestrobotics.co',
    description='Operator GUI for the Tron Ibis robot platform',
    license='Apache-2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'tron_ibis_gui = tron_ibis_gui.gui_node:main',
        ],
    },
)
