#include "geometry_msgs/msg/twist.hpp"

#include "rclcpp/rclcpp.hpp"

using std::placeholders::_1;

class roverSubscriber : public rclcpp::Node

{
 public:
  roverSubscriber() : Node("rover_subscriber")
  {
    subscriptionObject = this->create_subscription<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 20, std::bind(&roverSubscriber::callBackFunction, this, std::placeholders::_1));
  }

private:
  void callBackFunction(const geometry_msgs::msg::Twist::SharedPtr msg) const
  {

    float linear = msg->linear.x;
    float angular = msg->angular.z;

    RCLCPP_INFO(this->get_logger(), "Linear: %.2f | Angular: %.2f", linear, angular);
  }

  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr subscriptionObject;

};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<roverSubscriber>());
  rclcpp::shutdown();
  return 0;
}
