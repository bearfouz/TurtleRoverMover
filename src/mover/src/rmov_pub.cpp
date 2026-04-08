#include <chrono> //time lib

#include <memory>

#include <functional>

#include "geometry_msgs/msg/twist.hpp"

#include "rclcpp/rclcpp.hpp"

using namespace std::chrono_literals;

class roverPublisher : public rclcpp::Node

{
 public:
  roverPublisher() : Node("rover_publisher")
  {
    std::thread([this]() {
        while (true) {
            char input;
            std::cin >> input;

            if (input == 'w') direction = "forward";
            else if (input == 's') direction = "backward";
            else if (input == 'a') direction = "left";
            else if (input == 'd') direction = "right";
            else direction = "stop";
        }
    }).detach();

    publisherObject = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 20);
    timerObject = this->create_wall_timer(1000ms, std::bind(&roverPublisher::timer_callback, this));
  }

private:
  void timer_callback()
  {
    auto msg = geometry_msgs::msg::Twist();
    
    double linear_speed = 0.5;
    double angular_speed = 1.0;

    if (direction == "forward") {
        msg.linear.x = linear_speed;
    }
    else if (direction == "backward") {
        msg.linear.x = -linear_speed;
    }
    else if (direction == "left") {
        msg.angular.z = angular_speed;
    }
    else if (direction == "right") {
        msg.angular.z = -angular_speed;
    }
    else {
        // stop
        msg.linear.x = 0.0;
        msg.angular.z = 0.0;
    }

    //print the message to the console
    RCLCPP_INFO(this->get_logger(), "moving %s", direction.c_str());
    
    //publish the message to the topic
    publisherObject->publish(msg);
  }

    std::string direction = "stop";
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisherObject;
    rclcpp::TimerBase::SharedPtr timerObject;  
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<roverPublisher>());
  rclcpp::shutdown();
  return 0;
}
