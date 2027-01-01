from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_path
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource


# 入口函数
def generate_launch_description():
    # 控制器启动器
    controller_spawner = Node(
        package='controller_manager',
        executable='spawner',
        output='screen',
        arguments=['joint_state_broadcaster',
                   'arm_controller',
                   'diff_drive_controller'
                   ],
    )

    # 路径
    training_control_path = get_package_share_path('training_control')
    robot_path = training_control_path / 'urdf' / 'robot.urdf.xacro'

    training_bringup_path = get_package_share_path('training_bringup')
    launch_path = training_bringup_path / 'launch' / 'sim.launch.py'

    # 仿真对象与参数
    simulation = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(str(launch_path)),
        launch_arguments={
            'gui': 'true',
            'sensors': 'false',
            'robot_xacro': str(robot_path),
            'spawn': 'pickup',
        }.items()
    )

    return LaunchDescription([
        simulation,
        controller_spawner
    ])


