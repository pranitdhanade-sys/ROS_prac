#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>
#include <chrono>

using namespace std::chrono_literals;

class EchoNode : public rclcpp::Node
{
public:
    EchoNode() : Node("echo_node")
    {
        // Publisher to output_topic
        publisher_ = this->create_publisher<std_msgs::msg::String>("output_topic", 10);

        // Subscriber to input_topic
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "input_topic", 10,
            [this](const std_msgs::msg::String::SharedPtr msg)
            {
                RCLCPP_INFO(this->get_logger(), "Received: '%s'", msg->data.c_str());

                // Modify message and publish
                auto out_msg = std_msgs::msg::String();
                out_msg.data = "[Echo] " + msg->data;
                publisher_->publish(out_msg);
            });

        // Optional: Publish periodic message to input_topic internally
        timer_ = this->create_wall_timer(
            2s,
            [this]() -> void {
                auto msg = std_msgs::msg::String();
                msg.data = "Hello from timer!";
                publisher_->publish(msg); // publish to output_topic
            });
    }

private:
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<EchoNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
