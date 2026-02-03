#include<rclcpp/rclcpp.hpp>

int main(int argc, char **argv){

    rclcpp::init(argc, argv);

    auto node = std::make_shared<rclcpp::Node>(
        "my_node",
        "/robot1"
    );
    RCLCPP_INFO(
        node->get_logger(),
        "Node name: %s, Namespace: %s",
        node->get_name(),
        node->get_namespace()
    );

    rclcpp::spin(node);

    rclcpp::shutdown();
    return 0;

}