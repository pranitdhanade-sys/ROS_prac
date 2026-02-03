#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>
#include <chrono>

using namespace std::chrono_literals;

class QoSTalker : public rclcpp::Node
{
public:
    QoSTalker() : Node("qos_talker")
    {
        // Define custom QoS
        rclcpp::QoS qos_profile(
            rclcpp::KeepLast(5));   // history depth

        qos_profile
            .reliability(RMW_QOS_POLICY_RELIABILITY_RELIABLE)
            .durability(RMW_QOS_POLICY_DURABILITY_TRANSIENT_LOCAL);

        publisher_ = this->create_publisher<std_msgs::msg::String>(
            "qos_chatter", qos_profile);

        timer_ = this->create_wall_timer(
            1s,
            [this]() {
                auto msg = std_msgs::msg::String();
                msg.data = "QoS Message @ " + std::to_string(counter_++);
                RCLCPP_INFO(this->get_logger(), "Publishing: %s", msg.data.c_str());
                publisher_->publish(msg);
            });
    }

private:
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    int counter_ = 0;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<QoSTalker>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
