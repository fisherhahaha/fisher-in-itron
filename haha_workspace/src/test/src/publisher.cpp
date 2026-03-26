#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"
#include <chrono>

using namespace std::chrono_literals;


class GayZero : public rclcpp::Node {
    public:
    Gayzero() : Node("gayzero"), count_(0) {
        publisher_ = this->create_publisher<std_msgs::msg::int32>("count_topic",10);
        timer_ = this->create_wall_timer(1000ms, [this]() {timer_callback();});
    }

    private:
    void timer_callback(){
        auto message = std_msgs::msg::Int32();
        message.data = count_++;
        RCLCPP_INFO(this->get_logger(), "正在發佈: '%d'", message.data);
        publisher_->publish(message);
    }

    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::publisher<std_msgs::msg::Int32>::SharedPtr publisher_;
    int count_;
};

int main(int argc, char * argv[]){
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<GayZero>());
    rclcpp::shutdown();
    return 0;
}
