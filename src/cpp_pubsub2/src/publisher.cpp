#include "rclcpp/rclcpp.hpp"  //ROS2 C++ API
#include "std_msgs/msg/string.hpp"  //Standard String msg type
#include <chrono>   //Time utilities
#include <memory>   //Include smart pointer utilities like std::shared_ptr

using namespace std::chrono_literals; //// Allow writing 500ms or 1s directly

class MinimalPublisher : public rclcpp::Node {
public:
  MinimalPublisher() : Node("talker"), count_(0) {
    publisher_ = this->create_publisher<std_msgs::msg::String>("chatter", 10);
    timer_ = this->create_wall_timer(
      5s, std::bind(&MinimalPublisher::publish_message, this));
  }

private:
  void publish_message() {
    auto msg = std_msgs::msg::String();
    msg.data = "Hello from ROS 2 C++ node! Count: " + std::to_string(count_++);
    publisher_->publish(msg);
    RCLCPP_INFO(this->get_logger(), "Published: '%s'", msg.data.c_str());
  }

  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  size_t count_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MinimalPublisher>());
  rclcpp::shutdown();
  return 0;
}