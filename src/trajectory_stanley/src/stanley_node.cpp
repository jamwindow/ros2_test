// #include "rclcpp/rclcpp.hpp"
// #include "geometry_msgs/msg/twist.hpp"
// #include "nav_msgs/msg/path.hpp"

// class StanleyNode : public rclcpp::Node
// {
// public:
//     StanleyNode() : Node("stanley_node")
//     {
//         // Publisher để gửi vận tốc
//         cmd_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);

//         // Subscriber để nhận quỹ đạo (trajectory)
//         path_sub_ = this->create_subscription<nav_msgs::msg::Path>(
//             "planned_path", 10,
//             std::bind(&StanleyNode::path_callback, this, std::placeholders::_1)
//         );

//         RCLCPP_INFO(this->get_logger(), "Stanley Controller Node started!");
//     }

// private:
//     void path_callback(const nav_msgs::msg::Path::SharedPtr msg)
//     {
//         RCLCPP_INFO(this->get_logger(), "Received path with %zu poses", msg->poses.size());

//         // Tạo lệnh vận tốc đơn giản (test thôi)
//         auto cmd = geometry_msgs::msg::Twist();
//         cmd.linear.x = 0.5;   // tiến lên
//         cmd.angular.z = 0.0;  // chưa tính Stanley

//         cmd_pub_->publish(cmd);
//     }

//     rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_pub_;
//     rclcpp::Subscription<nav_msgs::msg::Path>::SharedPtr path_sub_;
// };

// int main(int argc, char * argv[])
// {
//     rclcpp::init(argc, argv);
//     rclcpp::spin(std::make_shared<StanleyNode>());
//     rclcpp::shutdown();
//     return 0;
// }


#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "nav_msgs/msg/path.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include <vector>
#include <cmath>

struct Waypoint
{
    double x;
    double y;
    bool reached;
};

class StanleyNode : public rclcpp::Node
{
public:
    StanleyNode() : Node("stanley_node")
    {
        cmd_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("teleop", 10);

        path_sub_ = this->create_subscription<nav_msgs::msg::Path>(
            "planned_path", 10,
            std::bind(&StanleyNode::path_callback, this, std::placeholders::_1)
        );

        odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
            "/model/marble_husky_sensor_config_1/odometry", 10,
            std::bind(&StanleyNode::odom_callback, this, std::placeholders::_1)
        );

        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(100),
            std::bind(&StanleyNode::timer_callback, this)
        );

        RCLCPP_INFO(this->get_logger(), "Stanley Node started!");
    }

private:
    void path_callback(const nav_msgs::msg::Path::SharedPtr msg)
    {
        waypoints_.clear();
        for (auto &pose : msg->poses)
        {
            Waypoint wp;
            wp.x = pose.pose.position.x;
            wp.y = pose.pose.position.y;
            wp.reached = false;
            waypoints_.push_back(wp);
        }
        current_idx_ = 0;
        RCLCPP_INFO(this->get_logger(), "Received path with %zu poses", waypoints_.size());
    }

    void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg)
    {
        robot_x_ = msg->pose.pose.position.x;
        robot_y_ = msg->pose.pose.position.y;
        robot_yaw_ = quaternionToYaw(
            msg->pose.pose.orientation.x,
            msg->pose.pose.orientation.y,
            msg->pose.pose.orientation.z,
            msg->pose.pose.orientation.w
        );
    }

    void timer_callback()
    {
        if (waypoints_.empty() || current_idx_ >= waypoints_.size())
        {
            // Dừng robot khi hết waypoint
            auto stop = geometry_msgs::msg::Twist();
            cmd_pub_->publish(stop);
            return;
        }

        auto &wp = waypoints_[current_idx_];

        double dx = wp.x - robot_x_;
        double dy = wp.y - robot_y_;
        double distance = std::sqrt(dx*dx + dy*dy);

        // Nếu gần waypoint → đánh dấu đạt, sang waypoint kế tiếp
        if (distance < 0.2)  // threshold 20 cm
        {
            waypoints_[current_idx_].reached = true;
            current_idx_++;
            return;
        }

        // Stanley control: tính yaw_error
        double path_yaw = std::atan2(dy, dx);
        double yaw_error = path_yaw - robot_yaw_;

        // Chuẩn hóa yaw_error về [-pi, pi]
        while (yaw_error > M_PI) yaw_error -= 2*M_PI;
        while (yaw_error < -M_PI) yaw_error += 2*M_PI;

        auto cmd = geometry_msgs::msg::Twist();

        // Nếu yaw_error lớn → quay tại chỗ
        if (std::fabs(yaw_error) > M_PI/6)  // >30 độ
        {
            cmd.linear.x = 0.0;
            cmd.angular.z = std::max(std::min(2.0*yaw_error, 1.0), -1.0); // clip ±1 rad/s
        }
        else
        {
            cmd.linear.x = 0.5; // đi thẳng
            cmd.angular.z = std::max(std::min(2.0*yaw_error, 0.5), -0.5); // quay nhẹ
        }

        cmd_pub_->publish(cmd);

        RCLCPP_INFO(this->get_logger(), "Moving to waypoint %zu: dist=%.2f, yaw_error=%.2f", current_idx_, distance, yaw_error);
    }


    double quaternionToYaw(double x, double y, double z, double w)
    {
        // yaw = atan2(2*(w*z + x*y), 1 - 2*(y*y + z*z))
        return std::atan2(2.0*(w*z + x*y), 1.0 - 2.0*(y*y + z*z));
    }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_pub_;
    rclcpp::Subscription<nav_msgs::msg::Path>::SharedPtr path_sub_;
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
    rclcpp::TimerBase::SharedPtr timer_;

    std::vector<Waypoint> waypoints_;
    size_t current_idx_ = 0;

    double robot_x_ = 0.0;
    double robot_y_ = 0.0;
    double robot_yaw_ = 0.0;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<StanleyNode>());
    rclcpp::shutdown();
    return 0;
}
