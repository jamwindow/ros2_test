#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "std_msgs/msg/float64.hpp"

class DiffDriveNode : public rclcpp::Node
{
public:
    DiffDriveNode() : Node("diff_drive_node"), wheel_base_(0.5), wheel_radius_(0.1)
    {
        // Subscriber: nhận lệnh vận tốc từ controller
        teleop_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
            "/teleop", 10,
            std::bind(&DiffDriveNode::cmd_callback, this, std::placeholders::_1)
        );

    // Publisher: xuất vận tốc bánh trái / bánh phải (Float64 to match gz.msgs.Double)
    left_pub_ = this->create_publisher<std_msgs::msg::Float64>("wheel_left_vel", 10);
    right_pub_ = this->create_publisher<std_msgs::msg::Float64>("wheel_right_vel", 10);

        RCLCPP_INFO(this->get_logger(), "Diff Drive Node started!");
    }

private:
    void cmd_callback(const geometry_msgs::msg::Twist::SharedPtr msg)
    {
        double v = msg->linear.x;     // vận tốc tuyến tính (m/s)
        double w = msg->angular.z;    // vận tốc góc (rad/s)

        // Công thức Differential Drive
        double v_r = (2 * v + w * wheel_base_) / (2 * wheel_radius_);
        double v_l = (2 * v - w * wheel_base_) / (2 * wheel_radius_);

        // Xuất ra topic
    auto left_msg = std_msgs::msg::Float64();
    auto right_msg = std_msgs::msg::Float64();

    left_msg.data = v_l;
    right_msg.data = v_r;

        left_pub_->publish(left_msg);
        right_pub_->publish(right_msg);

        RCLCPP_INFO(this->get_logger(), "v=%.2f, w=%.2f -> vL=%.2f, vR=%.2f",
                    v, w, v_l, v_r);
    }

    double wheel_base_;   // khoảng cách 2 bánh (m)
    double wheel_radius_; // bán kính bánh xe (m)

    rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr teleop_sub_;
    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr left_pub_;
    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr right_pub_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DiffDriveNode>());
    rclcpp::shutdown();
    return 0;
}
