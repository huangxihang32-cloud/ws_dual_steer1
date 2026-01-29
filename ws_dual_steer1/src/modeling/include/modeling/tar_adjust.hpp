#ifndef _tar_adjust_HPP
#define _tar_adjust_HPP

#include "modeling/motion.hpp"
#include "dynamic_reconfigure/server.h"
#include "modeling/pose_adjustConfig.h"

typedef struct
{
    float Kp,Ki,Kd;          		//比例、积分、微分系数
    float integral;          		//积分值
    float integral2;          		//积分值
}_pid;

typedef struct
{
    _pid pid_locat;                 //位置pid结构体
    _pid pid_direct;                //转向pid结构体
}_control;

_control control;

/* 参数服务器导入 */
double x_err=0.01;
double y_err=0.01;
double th_err=0.015;
bool tar_adjust_enable;          //是否使能终点位姿调整

ros::Publisher tar_control;      //发生位姿调整命令

void adjust_class_init(ros::NodeHandle& nh);
void Pose_adjust(void);
void dynamic_reconfigure_add(void);

#endif