# 复现指引

## 构建与启动
```bash
unset AMENT_PREFIX_PATH COLCON_PREFIX_PATH CMAKE_PREFIX_PATH
unset ROS_PACKAGE_PATH PYTHONPATH LD_LIBRARY_PATH

source /opt/ros/jazzy/setup.bash &&
rosdep update &&
rosdep install --from-paths src --ignore-src --rosdistro jazzy -y &&
source /opt/ros/jazzy/setup.bash &&
colcon build --symlink-install &&
source install/local_setup.bash &&
ros2 launch training_control control.launch.py
```

## 启动键盘控制

```bash
# 请确认已安装 teleop_twist_keyboard 包.
source /opt/ros/jazzy/setup.bash

ros2 run teleop_twist_keyboard teleop_twist_keyboard \
  --ros-args \
  -p stamped:=true \
  -p use_sim_time:=true \
  -r cmd_vel:=/diff_drive_controller/cmd_vel
```

## 机械臂控制

```bash
# 机械臂下放
source install/setup.bash 
ros2 run training_control arm_pull_down
```
```bash
# 机械臂上拉
source install/setup.bash 
ros2 run training_control arm_pull_up
```
```bash
# 吸盘开启与关闭
source install/setup.bash 
# enable
ros2 run training_control suction_control true
# disable
ros2 run training_control suction_control false
```

