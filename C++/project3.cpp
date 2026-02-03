#include <rclcpp/rclcpp.hpp>

class ParameterNode : public rclcpp::Node
{
public:
    ParameterNode() : Node("parameter_node")
    {
        // Declare a parameter with default value
        this->declare_parameter<double>("robot_speed", 1.0);

        // Get the initial value
        double speed = this->get_parameter("robot_speed").as_double();
        RCLCPP_INFO(this->get_logger(), "Initial robot_speed: %.2f", speed);

        // Callback when parameter changes
        param_callback_handle_ = this->add_on_set_parameters_callback(
            [this](const std::vector<rclcpp::Parameter> &params)
            {
                for (const auto &p : params)
                {
                    if (p.get_name() == "robot_speed")
                    {
                        RCLCPP_INFO(this->get_logger(), "robot_speed changed to: %.2f", p.as_double());
                    }
                }
                return rcl_interfaces::msg::SetParametersResult{true};
            });
    }

private:
    rclcpp::OnSetParametersCallbackHandle::SharedPtr param_callback_handle_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<ParameterNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
