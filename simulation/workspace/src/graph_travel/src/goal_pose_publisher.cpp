#include <chrono>
#include <functional>
#include <memory>
#include <string>
#include <thread> 

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include <geometry_msgs/msg/twist.hpp>
#include "tf2/LinearMath/Quaternion.h"
#include "nav2_msgs/action/navigate_to_pose.hpp"
#include "std_msgs/msg/bool.hpp"
#include "std_msgs/msg/int64.hpp"
#include "builtin_interfaces/msg/time.hpp"

#include "tf2/exceptions.h"
#include "tf2_ros/transform_listener.h"
#include "tf2_ros/buffer.h"

#include "graph.hpp"

using namespace GraphTravel;
using namespace std::chrono_literals;
using std::placeholders::_1;

namespace
{
    enum MasterState
    {
        TRAVELING = 0,
        MEETING = 1,
        LEADING = 2,
        PAUSING = 3,
        SEARCHING = 4,
    };

    float distance_remaining = 0;
    float old_distance_remaining = 0;
    int failed_pubs = 0;
    geometry_msgs::msg::PoseStamped old_msg;
    float x_shift = 0.0;
    float y_shift = 0.0;
    bool cmd_shutdown_flag = false;
}

class GoalPosePublisher : public rclcpp::Node
{
public:
    GoalPosePublisher()
        : Node("goal_pose_publisher")
    {
        RCLCPP_INFO(this->get_logger(), "Started");
        this->declare_parameter("allow_travel", false);
        this->declare_parameter("is_sim", true);

        publisher_ = this->create_publisher<geometry_msgs::msg::PoseStamped>("/goal_pose", 1);

        cmd_vel_allower_pub = this->create_publisher<std_msgs::msg::Bool>("/is_cmd_vel_allow", 1); // Топик разрешающий/запрещающий движение мастера (КОСТЫЛЬ)

        subscription_ = this->create_subscription<nav2_msgs::action::NavigateToPose_FeedbackMessage>(
            "/navigate_to_pose/_action/feedback", 1, std::bind(&GoalPosePublisher::topic_callback, this, _1));

        cmd_vel_subscription = this->create_subscription<std_msgs::msg::Bool>(
            "/is_cmd_vel_allow", 10, std::bind(&GoalPosePublisher::allow_cb, this, _1));

        state_subscription = this->create_subscription<std_msgs::msg::Int64>(
            "/curr_master_state", 10, std::bind(&GoalPosePublisher::state_cb, this, _1));

        timer_ = this->create_wall_timer(
            100ms, std::bind(&GoalPosePublisher::timer_callback, this));

        cmd_vel_pub = this->create_publisher<geometry_msgs::msg::Twist>("/master/cmd_vel", 10);

        tf_buffer_ =
            std::make_unique<tf2_ros::Buffer>(this->get_clock());
        tf_listener_ =
            std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);
        master_state_pub = this->create_publisher<std_msgs::msg::Int64>("/set_master_state", 1);
        graph = Graph();
    }

private:
    void master_cmd_vel_stop()
    {
        std_msgs::msg::Bool cmd_vel_allow_msg; // Отправляем стоп движения
        cmd_vel_allow_msg.data = false;
        cmd_vel_allower_pub->publish(cmd_vel_allow_msg);
    }

    void master_cmd_vel_allow()
    {
        std_msgs::msg::Bool cmd_vel_allow_msg; // Отправляем
        cmd_vel_allow_msg.data = true;
        cmd_vel_allower_pub->publish(cmd_vel_allow_msg);
    }

    void timer_callback()
    {
        RCLCPP_INFO(this->get_logger(), "Master state: '%i, allow_travel: %d", currState, this->get_parameter("allow_travel").as_bool());

        if (currState == MasterState::PAUSING || currState == MasterState::MEETING)
        {
            // geometry_msgs::msg::PoseStamped message = graph.basePose();

            // message.header.frame_id = "map";
            // message.header.stamp = this->get_clock()->now();

            // RCLCPP_INFO(this->get_logger(), "Publishing: '%lf %lf, %lf %lf'", message.pose.position.x, message.pose.position.y,
            //             distance_remaining, old_distance_remaining);

            // publisher_->publish(message);
        }
        else if (currState == MasterState::SEARCHING)
        {
            //master_cmd_vel_allow();

            // крутиться
            master_cmd_vel_stop();
            // std::this_thread::sleep_for(100ms);

        }
        else if (currState == MasterState::LEADING)
        {
            master_cmd_vel_allow();

            geometry_msgs::msg::PoseStamped message = graph.basePose();


            message.header.frame_id = "map";
            message.header.stamp = this->get_clock()->now();


            if (this->get_parameter("is_sim").as_bool())
            {
                x_shift = 0.0;
                y_shift = 0.0;
            }
            else
            {
                x_shift = 0.34;
                y_shift = 0.18;
            }
            message.pose.position.x += x_shift;
            message.pose.position.y += y_shift;

            publisher_->publish(message);


        }
        else if (currState == MasterState::TRAVELING)
        {

            if (!this->get_parameter("allow_travel").as_bool())
            {
                return;
            }

            master_cmd_vel_allow();

            geometry_msgs::msg::PoseStamped message;
            old_msg = graph.currentMsg();
            float delta_distance_remaining = distance_remaining - old_distance_remaining;
            if (delta_distance_remaining < 0.1)
            {
                failed_pubs++;
            }

            if (distance_remaining < 0.3)
            {
                message = graph.dropMsg();
                failed_pubs = 0;
            }
            else
            {
                message = graph.currentMsg();

                if (message == old_msg && failed_pubs == 10)
                {
                    message = graph.dropMsg();
                    failed_pubs = 0;
                }
            }

            message.header.frame_id = "map";
            message.header.stamp = this->get_clock()->now();
            RCLCPP_INFO(this->get_logger(), "Publishing: '%lf %lf, %lf %lf'", message.pose.position.x, message.pose.position.y,
                        distance_remaining, old_distance_remaining);
            if (this->get_parameter("is_sim").as_bool())
            {
                x_shift = 0.0;
                y_shift = 0.0;
            }
            else
            {
                x_shift = 0.34;
                y_shift = 0.18;
            }
            message.pose.position.x += x_shift;
            message.pose.position.y += y_shift;

            publisher_->publish(message);
        }
    }

    void topic_callback(const nav2_msgs::action::NavigateToPose_FeedbackMessage &log)
    {
        old_distance_remaining = distance_remaining;
        distance_remaining = log.feedback.distance_remaining;
    }

    void allow_cb(const std_msgs::msg::Bool &is_cmd_vel_allow)
    {
        if (cmd_shutdown_flag)
        {
            return;
        }

        if (is_cmd_vel_allow.data)
        {
            // rclcpp::Parameter allow_travel("allow_travel", false);
            // this->set_parameter(allow_travel);

            cmd_shutdown_flag = true;
        }
    }

    void state_cb(const std_msgs::msg::Int64 &stateId)
    {
        const long long int stateInt = stateId.data;

        switch (stateInt)
        {
        case (MasterState::TRAVELING):
        {
            currState = MasterState::TRAVELING;
        }
        break;
        case (MasterState::MEETING):
        {
            currState = MasterState::MEETING;
        }
        break;
        case (MasterState::LEADING):
        {
            currState = MasterState::LEADING;
        }
        break;
        case (MasterState::PAUSING):
        {
            currState = MasterState::PAUSING;
        }
        break;
        case (MasterState::SEARCHING):
        {
            currState = MasterState::SEARCHING;
        }
        break;
        }
    }

    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr publisher_;
    rclcpp::Subscription<nav2_msgs::action::NavigateToPose_FeedbackMessage>::SharedPtr subscription_;
    rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr cmd_vel_subscription;
    rclcpp::Subscription<std_msgs::msg::Int64>::SharedPtr state_subscription;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_pub;
    rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr cmd_vel_allower_pub;
    rclcpp::Publisher<std_msgs::msg::Int64>::SharedPtr master_state_pub;

    std::shared_ptr<tf2_ros::TransformListener> tf_listener_{nullptr};
    std::unique_ptr<tf2_ros::Buffer> tf_buffer_;

    Graph graph;
    MasterState currState = MasterState::TRAVELING;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<GoalPosePublisher>());
    rclcpp::shutdown();
    return 0;
}
