#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

class MultiListener : public rclcpp::Node
{
public:
    MultiListener() : Node("multi_listener_node")
    {
        // Create a reentrant callback group (allow multiple callbacks concurrently)
        callback_group_ = this->create_callback_group(
            rclcpp::CallbackGroupType::Reentrant);

        rclcpp::SubscriptionOptions sub_options;
        sub_options.callback_group = callback_group_;

        // Subscriber to topic1
        sub1_ = this->create_subscription<std_msgs::msg::String>(
            "topic1", 10,
            [this](const std_msgs::msg::String::SharedPtr msg) {
                RCLCPP_INFO(this->get_logger(), "[topic1] Received: '%s'", msg->data.c_str());
                // Simulate long processing
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
            }, sub_options);

        // Subscriber to topic2
        sub2_ = this->create_subscription<std_msgs::msg::String>(
            "topic2", 10,
            [this](const std_msgs::msg::String::SharedPtr msg) {
                RCLCPP_INFO(this->get_logger(), "[topic2] Received: '%s'", msg->data.c_str());
                // Simulate long processing
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
            }, sub_options);
    }

private:
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr sub1_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr sub2_;
    rclcpp::CallbackGroup::SharedPtr callback_group_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    // Use multi-threaded executor
    auto node = std::make_shared<MultiListener>();
    rclcpp::executors::MultiThreadedExecutor executor;
    executor.add_node(node);
    executor.spin();

    rclcpp::shutdown();
    return 0;
}
