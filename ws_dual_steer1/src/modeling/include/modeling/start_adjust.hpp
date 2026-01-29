#ifndef _start_adjust_HPP
#define _start_adjust_HPP

#include "modeling/tar_adjust.hpp"

ros::Subscriber global_plan;    //接收全局路径
nav_msgs::Path gplan;           //保存全局路径
double g_yaw;                   //全局路径开始时的偏航角
uint8_t nav_start;              //方向调整结束后导航开始
double gxte;                    //偏航角差
double xt_err;                  //开始角度调整的误差大小,参数服务器导入
double start_vxb,start_vyb,start_vthb;    //角度调整的cmd_vel命令参数
double start_acc;               //当给定新目标点且目前速度为等于0时，使用该加速度使速度等于0
double start_angle_acc;

void start_adjust_init(ros::NodeHandle& nh);
void start_pose_adjust(void);

#endif