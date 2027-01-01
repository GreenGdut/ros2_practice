# 复现指引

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

