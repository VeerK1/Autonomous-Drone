#include <cmath>
#include <chrono>
#include <limits>
#include <memory>

#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <px4_msgs/msg/offboard_control_mode.hpp>
#include <px4_msgs/msg/trajectory_setpoint.hpp>
#include <px4_msgs/msg/vehicle_odometry.hpp>

using namespace std::chrono_literals;


class CmdVelBridge : public rclcpp::Node
{
  public:
    CmdVelBridge() : Node("cmd_vel_bridge")
    {
      RCLCPP_INFO(this->get_logger(), "CmdVelBridge node has been started.");

      rmw_qos_profile_t qos_profile = rmw_qos_profile_sensor_data;
      auto qos = rclcpp::QoS(rclcpp::QoSInitialization(qos_profile.history, 1), qos_profile);
      
      cmd_vel_subcscriber_ = this->create_subscription<geometry_msgs::msg::Twist>(
        "cmd_vel", 10,
        std::bind(&CmdVelBridge::cmdVelCallback, this, std::placeholders::_1));
    }
  private:
    void cmdVelCallback(const geometry_msgs::msg::Twist::SharedPtr msg)
    {
      // Process the received cmd_vel message here
      RCLCPP_INFO(this->get_logger(), "Received cmd_vel message: linear_x=%f, linear_y=%f, linear_z=%f",
                  msg->linear.x, msg->linear.y, msg->linear.z);
      
      latest_twist_ = *msg;
    }

    rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_subcscriber_;
}

int main(int argc, char ** argv)
{
  (void) argc;
  (void) argv;

  printf("hello world drone_controls package\n");
  return 0;
}
