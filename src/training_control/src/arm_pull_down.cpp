#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "control_msgs/action/follow_joint_trajectory.hpp"
#include "trajectory_msgs/msg/joint_trajectory_point.hpp"

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node = rclcpp::Node::make_shared("arm_pull_down");

    auto client = rclcpp_action::create_client<
    control_msgs::action::FollowJointTrajectory>(
        node,
        "/arm_controller/follow_joint_trajectory"
    ); // 函数模板 joint_trajectory_controller的action类型 

    if (!client->wait_for_action_server(std::chrono::seconds(5)))
    {
        RCLCPP_ERROR(node->get_logger(), "Action server not available"); // ROS 错误宏
        rclcpp::shutdown();
        return 1;
    }
    RCLCPP_INFO(node->get_logger(), "Action server is ready!");

    control_msgs::action::FollowJointTrajectory::Goal goal;

    goal.trajectory.joint_names = {
        "arm_1_joint",
        "arm_2_joint",
        "arm_3_joint",
        "arm_4_joint"
    };
    
    trajectory_msgs::msg::JointTrajectoryPoint point; // 轨迹点
    point.positions = {0.0, 0.82612, -0.30621, 1.05089};
    point.time_from_start.sec = 5;
    point.time_from_start.nanosec = 0;
    goal.trajectory.points.push_back(point); 
    
    auto goal_future = client->async_send_goal(goal); // 异步 send goal
    if (rclcpp::spin_until_future_complete(node, goal_future)
        != rclcpp::FutureReturnCode::SUCCESS) // 是否成功发送，server是否拒绝goal
    {
        RCLCPP_ERROR(node->get_logger(), "Failed to send goal");
        rclcpp::shutdown();
        return 1;
    }

    auto goal_handle = goal_future.get(); // get the goal handle from server.
    if (!goal_handle) // server是否返回结果句柄
    {
        RCLCPP_ERROR(node->get_logger(), "Goal rejected");
        rclcpp::shutdown();
        return 1;
    }
    RCLCPP_INFO(node->get_logger(), "Goal accepted!");

    auto result_future = client->async_get_result(goal_handle); // 请求获取result
    if (rclcpp::spin_until_future_complete(node, result_future)
        != rclcpp::FutureReturnCode::SUCCESS)
    {
        RCLCPP_ERROR(node->get_logger(), "Failed to get result");
        rclcpp::shutdown();
        return 1;
    }
    auto wrapped_result = result_future.get(); // 获取结果结构体

    if (wrapped_result.code == rclcpp_action::ResultCode::SUCCEEDED)
    {
        RCLCPP_INFO(node->get_logger(), "Trajectory succeeded!");
    }
    else
    {
        RCLCPP_ERROR(node->get_logger(), "Trajectory failed!");

        if (wrapped_result.result)
        {
            RCLCPP_ERROR(node->get_logger(),
                "Error code: %d, Error message: %s",
                wrapped_result.result->error_code,
                wrapped_result.result->error_string.c_str());
        }

        rclcpp::shutdown();
        return 1;
    }

    rclcpp::shutdown();

    return 0;
}
