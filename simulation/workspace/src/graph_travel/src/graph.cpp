#include "graph.hpp"
#include <vector>

using namespace GraphTravel;

namespace
{
    constexpr double RIGHT_DIR = 0;
    constexpr double UP_DIR = 1.57;
    constexpr double LEFT_DIR = 3.14;
    constexpr double DOWN_DIR = 4.71;
    constexpr size_t POINTS_NUM = 52;
    const std::array<Point, POINTS_NUM> pt_array = {
        Point(-0.5, 0.5, 1.57),
        Point(-0.5, 0.5, 3.14),
        Point(-0.5, 0.5, 4.71),
        Point(-0.5, 0.5, 0.00),
        Point(-0.5, 0.5, 0.00),
        Point(-0.5, 0.5, 1.57),
        Point(-0.5, 0.5, 3.14),
        Point(-2.5, 0.5, 4.71),
        Point(-2.5, 0.5, 4.71),
        Point(-2.5, 0.5, 0.00),
        Point(-2.5, 0.5, 1.57),
        Point(-2.5, 0.5, 2.36),
        Point(-2.5, 2.0, 3.14),
        Point(-2.5, 2.0, 3.14),
        Point(-2.5, 2.0, 4.71),
        Point(-2.5, 1.0, 5.50),
        Point(-0.5, 2.5, 1.57),
        Point(-0.5, 2.5, 1.57),
        Point(-0.5, 2.5, 3.14),
        Point(-0.5, 2.5, 4.71),
        Point(-0.5, 2.5, 4.71),
        Point(-0.5, 1.0, 4.71),
        Point(-0.5, 1.0, 4.71),
        Point(+2.5, 0.5, 0.00),
        Point(+2.5, 0.5, 0.00),
        Point(+2.5, 0.5, 4.71),
        Point(+2.5, 0.5, 3.14),
        Point(+2.5, 0.5, 1.57),
        Point(+2.5, 0.5, 0.79),
        Point(+2.5, 1.0, 1.57),
        Point(+1.5, 1.5, 3.14),
        Point(+1.5, 1.5, 4.71),
        Point(+1.5, 1.5, 0.00),
        Point(+1.5, 1.5, 1.57),
        Point(+1.5, 1.5, 3.14),
        Point(+1.5, 1.5, 3.93),
        Point(+0.5, 1.5, 4.71),
        Point(+0.5, 1.5, 4.71),
        Point(+0.5, 1.5, 0.00),
        Point(+0.5, 1.5, 1.57),
        Point(+0.5, 1.5, 2.36),
        Point(+0.5, 2.5, 3.14),
        Point(+0.5, 2.5, 3.14),
        Point(+0.5, 2.5, 4.71),
        Point(+0.5, 2.5, 5.50),
        Point(+0.5, 2.5, 1.57),
        Point(+0.5, 2.5, 1.57),
        Point(+0.5, 3.5, 2.36),
        Point(+0.5, 3.5, 2.36),
        Point(-0.5, 3.0, 3.92),
        Point(-0.5, 2.0, 4.71),
        Point(-0.5, 1.0, 4.71),
    };
    Point base_point(-0.5, 0.0, DOWN_DIR);
}

Point::Point(double x, double y, double yaw)
{
    this->x = x;
    this->y = y;
    this->yaw = yaw;
}

Graph::Graph()
{

    node_array = new geometry_msgs::msg::PoseStamped[POINTS_NUM];
    current_idx = 0;
    repeat = false;

    for (size_t i = 0; i < POINTS_NUM; i++)
    {
        auto msg = geometry_msgs::msg::PoseStamped();
        tf2::Quaternion q;
        q.setRPY(0, 0, pt_array[i].yaw);

        msg.pose.position.x = pt_array[i].x;
        msg.pose.position.y = pt_array[i].y;
        msg.pose.position.z = 0;
        msg.pose.orientation.x = q.getX();
        msg.pose.orientation.y = q.getY();
        msg.pose.orientation.z = q.getZ();
        msg.pose.orientation.w = q.getW();

        node_array[i] = msg;
    }

    auto msg = geometry_msgs::msg::PoseStamped();
    tf2::Quaternion q;
    q.setRPY(0, 0, base_point.yaw);

    msg.pose.position.x = base_point.x;
    msg.pose.position.y = base_point.y;
    msg.pose.position.z = 0;
    msg.pose.orientation.x = q.getX();
    msg.pose.orientation.y = q.getY();
    msg.pose.orientation.z = q.getZ();
    msg.pose.orientation.w = q.getW();

    base_pose = msg;
}

Graph::~Graph()
{
    // delete node_array;
}

geometry_msgs::msg::PoseStamped Graph::basePose()
{
    return base_pose;
}

geometry_msgs::msg::PoseStamped Graph::dropMsg()
{
    if (!repeat)
    {
        repeat = true;
        return currentMsg();
    }
    geometry_msgs::msg::PoseStamped *msg = &node_array[current_idx];
    if (current_idx == POINTS_NUM - 1)
    {
        current_idx = 0;
    }
    else
    {
        current_idx++;
    }
    return *msg;
}

geometry_msgs::msg::PoseStamped Graph::currentMsg()
{
    return node_array[current_idx];
}