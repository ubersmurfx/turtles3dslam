#pragma once

#include "geometry_msgs/msg/pose_stamped.hpp"
#include "tf2/LinearMath/Quaternion.h"

namespace GraphTravel
{
    class Point
    {
    public:
        double x;
        double y;
        double yaw;

        explicit Point(double x, double y, double yaw);
    };

    class Graph
    {
    private:
        geometry_msgs::msg::PoseStamped *node_array;
        geometry_msgs::msg::PoseStamped base_pose;
        size_t current_idx;

    public:
        Graph();
        ~Graph();

        geometry_msgs::msg::PoseStamped basePose();
        geometry_msgs::msg::PoseStamped dropMsg();
        geometry_msgs::msg::PoseStamped currentMsg();
        bool repeat;
    };
}