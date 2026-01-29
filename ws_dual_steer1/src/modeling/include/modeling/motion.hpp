#ifndef _motion_H
#define _motion_H

#include <ros/ros.h>
#include <geometry_msgs/Twist.h>
#include <math.h>
#include <iostream>
#include "tf2_ros/transform_broadcaster.h"
#include "geometry_msgs/TransformStamped.h"
#include "tf2/LinearMath/Quaternion.h"
#include <nav_msgs/Odometry.h>
#include <tf/transform_broadcaster.h>
#include "sensor_msgs/JointState.h"
#include "std_msgs/Float64MultiArray.h"
#include <controller_manager/controller_manager.h>
#include <cmath>
#include "geometry_msgs/PoseWithCovarianceStamped.h"
#include "nav_msgs/Path.h"
#include "tf2_ros/transform_listener.h"
#include "tf2_geometry_msgs/tf2_geometry_msgs.h"
#include "geometry_msgs/PointStamped.h"
#include "actionlib_msgs/GoalID.h"
#include "actionlib/client/simple_action_client.h"
#include "actionlib_msgs/GoalID.h"
#include "move_base_msgs/RecoveryStatus.h"

double rear_steer_center_length,front_steer_center_length;  //舵轮到中心点的固定距离
double rear_steer_regular_angle,front_steer_regular_angle;  //舵轮安装的固定角度
double steer_wheels_radius;                                 //舵轮半径
double real_steer_rear_angle,real_steer_front_angle;        //外部输入的两舵轮实时角度(rad)
double real_steer_rear_speed,real_steer_front_speed;        //外部输入的两舵轮实时速度(m/s)
double a,b,c,d;                                             //计算控制指令和里程计用的参数
ros::Time current_time, last_time;                          //当前计算里程计时间和上次计算里程计的时间
nav_msgs::Odometry odom;                                    //里程计信息

ros::Publisher position_pub;                   //舵轮角度控制
ros::Publisher velocity_pub;                   //舵轮速度控制
ros::Publisher ekf_odom_pub;                   //卡尔曼滤波后的里程计
ros::Publisher tar_cancel;                     //机器人到达目标后取消导航
ros::Subscriber sub;                           //cmd_vel话题接收者
ros::Subscriber joint_state_sub;               //接收舵轮状态
ros::Publisher odom_pub;                       //里程计话题的发布
ros::Subscriber ekf_odom_sub;                  //接收卡尔曼滤波后的odom
ros::Subscriber Tar_dir_sub;                   //接收导航最终目标
ros::Subscriber Recovery_behavior_sub;         //订阅恢复行为信息
ros::Subscriber global_plan_sub;               //全局路径信息
ros::Publisher new_goal_pub;                   //新目标点发布
// geometry_msgs::TransformStamped tfs;        //里程计坐标的tf转换文件
// tf2_ros::TransformBroadcaster broadcaster;  //里程计的tf转换话题发布者

/* 参数服务器 */
double odom_control_frequency=200;
double v=0.05;
double ang=0.174532922;
double ang_mis=0.017453292;
double Tar_xe=0.4;
double Tar_ye=0.4;
double max_vel_theta=0.785398163;

double steer_rear_angle,steer_front_angle;     //命令转换的舵轮角度
double last_steer_rear_angle,last_steer_front_angle;
uint8_t s,i;                                   //逻辑标志
tf2_ros::Buffer buffer;                        //存储坐标系相对关系
geometry_msgs::PoseStamped tar_Pose,tar_Pose_final;        //导航目标点
uint8_t tar_ok,adjust_ok,go_ok,new_goal_ok;                //逻辑标志
bool start_adjust_open;          //是否开启导航前的方向调整,参数服务器给出

nav_msgs::Path global_Path;      //全局路径
float new_goal_dis;              //中间目标的路程大小,参数服务器给出

/* 用于计算里程计 */
double x;       //x方向位置
double y;       //y方向位置
double th;      //偏航角
double vx;      //x方向速度
double vy;      //y方向速度
double vth;     //转向速度

/* 方差信息,参考下面几个
self.imu_data.orientation_covariance = [1e6, 0, 0, 0, 1e6, 0, 0, 0, 1e-6]
self.imu_data.angular_velocity_covariance = [1e6, 0, 0, 0, 1e6, 0, 0, 0, 1e-6]
self.imu_data.linear_acceleration_covariance = [-1,0,0,0,0,0,0,0,0]
ODOM_POSE_COVARIANCE = [1e-3, 0, 0, 0, 0, 0, 
                        0, 1e-3, 0, 0, 0, 0,
                        0, 0, 1e6, 0, 0, 0,
                        0, 0, 0, 1e6, 0, 0,
                        0, 0, 0, 0, 1e6, 0,
                        0, 0, 0, 0, 0, 1e3]
ODOM_POSE_COVARIANCE2 = [1e-9, 0, 0, 0, 0, 0, 
                         0, 1e-3, 1e-9, 0, 0, 0,
                         0, 0, 1e6, 0, 0, 0,
                         0, 0, 0, 1e6, 0, 0,
                         0, 0, 0, 0, 1e6, 0,
                         0, 0, 0, 0, 0, 1e-9]

ODOM_TWIST_COVARIANCE = [1e-3, 0, 0, 0, 0, 0, 
                         0, 1e-3, 0, 0, 0, 0,
                         0, 0, 1e6, 0, 0, 0,
                         0, 0, 0, 1e6, 0, 0,
                         0, 0, 0, 0, 1e6, 0,
                         0, 0, 0, 0, 0, 1e3]
ODOM_TWIST_COVARIANCE2 = [1e-9, 0, 0, 0, 0, 0, 
                          0, 1e-3, 1e-9, 0, 0, 0,
                          0, 0, 1e6, 0, 0, 0,
                          0, 0, 0, 1e6, 0, 0,
                          0, 0, 0, 0, 1e6, 0,
                          0, 0, 0, 0, 0, 1e-9]
*/
//移动：姿态方差
const double ODOM_POSE_COVARIANCE[]{1e-3, 1e-3, 1e6, 1e6, 1e6, 1e3};
//移动：扭曲方差
const double ODOM_TWIST_COVARIANCE[]{1e-3, 1e-3, 1e6, 1e6, 1e6, 1e3};
//静止：姿态方差
const double ODOM_POSE_COVARIANCE_STOP[]{1e-9, 1e-3, 1e-9, 1e6, 1e6, 1e6, 1e-9};
//静止：扭曲方差
const double ODOM_TWIST_COVARIANCE_STOP[]{1e-9, 1e-3, 1e-9, 1e6, 1e6, 1e6, 1e-9};

uint8_t halt=0,halt2=0,halt3=0,halt4=0;
uint8_t f=0;
uint8_t go_start=0;

geometry_msgs::TransformStamped Real_time_pose_acquisition(void);
double getYaw(geometry_msgs::Quaternion Quaternion);

void publish_new_goal(void);
void cancel_nav_tar(void);
void class_init(ros::NodeHandle& nh);
void odom_calculate(void);

#endif