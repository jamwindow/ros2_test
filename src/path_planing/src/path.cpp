#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/path.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"

using namespace std::chrono_literals;

class PathPublisher : public rclcpp::Node
{
public:
    PathPublisher() : Node("path_publisher")
    {
        publisher_ = this->create_publisher<nav_msgs::msg::Path>("/planned_path", 10);
        timer_ = this->create_wall_timer(1000ms, std::bind(&PathPublisher::publishPath, this));
    }

private:
    void publishPath()
    {
        nav_msgs::msg::Path path;
        path.header.stamp = this->now();
        path.header.frame_id = "map";

        for (int i = 0; i < 10; i++)
        {
            geometry_msgs::msg::PoseStamped pose;
            pose.header = path.header;
            pose.pose.position.x = i * 0.5;  // 0.5m mỗi bước
            pose.pose.position.y = 0.0;
            pose.pose.orientation.w = 1.0;   // không quay
            path.poses.push_back(pose);
        }

        publisher_->publish(path);
        RCLCPP_INFO(this->get_logger(), "Published path with %zu points", path.poses.size());
    }

    rclcpp::Publisher<nav_msgs::msg::Path>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<PathPublisher>());
    rclcpp::shutdown();
    return 0;
}
    