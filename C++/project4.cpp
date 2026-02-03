#include<rclcpp/rclcpp.hpp>
#include<chrono>
#include<std_msgs/msg/string.hpp>

using namespace std::chrono_literals;

class Talker : public rclcpp::Node{
    public:
        Talker() : Node("talker_node"){
            publisher = this->create_publisher<std_msgs::msg::String>("chatter", 10);

            timer = this->create_wall_timer(
                500ms,
                [this]() -> void {
                    auto message = std_msgs::msg::String();
                    message.data = "Hello, ROS2!";
                    RCLCPP_INFO(this->get_logger(), "Publishing: '%s'", message.data.c_str());
                    publisher_->publish(message);
                }
            );
        }
    private:
        rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
        rclcpp::TimerBase::SharedPtr timer;
    };

    int main(int argc, char **argv){
        rclcpp:init(argc, argv);
        auto node = std::make_shared<Talker>();
        rclcpp::spin(node);
        rclcpp::shutdown();
        return 0;
    }