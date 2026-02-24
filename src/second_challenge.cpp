#include "second_challenge/second_challenge.hpp"
#include <stdio.h>
#include <math.h>
#include <chrono>

//㎳単位を使用するため
using namespace std::chrono_literals;

SecondChallenge::SecondChallenge() : Node("SecondChallenge")
{
    //100ms(10Hz)ごとに実行
    timer_ = this->create_wall_timer(100ms ,std::bind(&SecondChallenge::timer_callback, this));
    scan_sub_ = this->create_subscription<sensor_msgs::msg::LaserScan>("scan", 10, std::bind(&SecondChallenge::scan_callback, this, std::placeholders::_1));
    cmd_vel_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
}

void SecondChallenge::timer_callback()
{
    set_cmd_vel();
}

void SecondChallenge::scan_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg)
{
    scan_ = *msg;
}

bool SecondChallenge::can_move()
{
    return scan_.has_value();
}

bool SecondChallenge::is_goal()
{
    if(!can_move()) return false;

    if(calc_distance() <= goal_dist_) {
        return true;
    }
    return false;
}

double SecondChallenge::calc_distance()
{
    //ロボットの真正面にある一番近い障害物までの距離: ranges配列の中央要素
    return scan_->ranges[scan_->ranges.size() / 2];
}

void SecondChallenge::run(float velocity, float omega)
{
    auto message = geometry_msgs::msg::Twist();
    if(is_goal() == true){
        message.linear.x = 0.0;
        message.angular.z = 0.0;
        RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 1000, "Goal Reached!");
    }else{
        message.linear.x = velocity;
        message.angular.z = omega;
    }
    cmd_vel_pub_->publish(message);
}

void SecondChallenge::set_cmd_vel()
{
    if(can_move()){
        run(velocity_,0.0);
    }   
}
