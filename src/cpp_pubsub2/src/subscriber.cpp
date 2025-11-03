#include "rclcpp/rclcpp.hpp"          // Core ROS 2 C++ API
#include "std_msgs/msg/string.hpp"    // Message type used by publisher
#include <memory>                     // For smart pointers

using std::placeholders::_1;          // Used in std::bind for callback argument placeholder

class MinimalSubscriber : public rclcpp::Node
{
public:
  MinimalSubscriber()
  : Node("listener")                  // Initialize node name
  {
    // Create a subscriber to topic "topic"
    subscription_ = this->create_subscription<std_msgs::msg::String>(
      "chatter",                        // Topic name
      10,                             // QoS (queue) size
      std::bind(&MinimalSubscriber::topic_callback, this, _1) // Bind callback
    );

    RCLCPP_INFO(this->get_logger(), "Listener node started, waiting for messages...");
  }

private:
  // Callback function executed whenever a message is received
  void topic_callback(const std_msgs::msg::String::SharedPtr msg) const
  {
    RCLCPP_INFO(this->get_logger(), "I heard: '%s'", msg->data.c_str());
  }

  // Subscriber handle (shared pointer)
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};

// Entry point
int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);                         // Initialize ROS 2
  rclcpp::spin(std::make_shared<MinimalSubscriber>());   // Spin keeps node active, processing messages
  rclcpp::shutdown();                               // Clean up on exit
  return 0;
}
