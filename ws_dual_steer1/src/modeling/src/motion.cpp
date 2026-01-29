#include "modeling/start_adjust.hpp"

/* 实时位姿获取 */
geometry_msgs::TransformStamped Real_time_pose_acquisition(void)
{
    geometry_msgs::TransformStamped tfs;
    try
    {
        tfs = buffer.lookupTransform("map","base_footlink",ros::Time(0));
    }
    catch(const std::exception& e)
    {
        ROS_INFO("异常信息:%s",e.what());
    }
    return tfs;
}
/* 获取偏航角 */
double getYaw(geometry_msgs::Quaternion Quaternion)
{
    tf::Quaternion mtf;
    geometry_msgs::Quaternion yaw_quat=Quaternion;
    tf::quaternionMsgToTF(yaw_quat,mtf);
    double result=tf::getYaw(mtf);
    return result;
}


/* cmd_vel话题接收回调 */
static void steer_Msg(const geometry_msgs::Twist::ConstPtr& Twist)
{
    geometry_msgs::Twist tw;
    /* 调整开始方向 */
    if(nav_start==0 && start_adjust_open==true)
    {
        tw.angular.z=start_vthb;
        tw.linear.x=start_vxb;
        tw.linear.y=start_vyb;
        tw.angular.z=tw.angular.z>max_vel_theta ? max_vel_theta:(tw.angular.z<-max_vel_theta ? -max_vel_theta:tw.angular.z);
    }
    /* 直接开始导航 */
    else
    {
        tw=*Twist;
    }
    
    double steer_rear_speed,steer_front_speed;   //命令转换的舵轮速度
    double Twist_angular_z=tw.angular.z*2;   //不知道为什么转向速度需乘以2

    /* 舵轮角度和速度计算 */
    if(tw.linear.x==0 && tw.linear.y==0 && Twist_angular_z==0)
    {
        steer_rear_angle=0;
        steer_front_angle=0;
    }
    else if(tw.linear.x==0 && tw.linear.y!=0 && Twist_angular_z==0)
    {
        steer_rear_angle=M_PI/2;
        steer_front_angle=M_PI/2;
    }
    else
    {
        steer_rear_angle=atan((tw.linear.y-b*Twist_angular_z)/(tw.linear.x-a*Twist_angular_z));
        steer_front_angle=atan((tw.linear.y+d*Twist_angular_z)/(tw.linear.x+c*Twist_angular_z));
    }

    //舵轮旋转角度大于ang,底盘停止
    if(fabs(steer_rear_angle-real_steer_rear_angle)+fabs(steer_front_angle-real_steer_front_angle)>=ang || s!=0)
    {
        steer_rear_speed=0;
        steer_front_speed=0;
        if(fabs(real_steer_rear_speed)<=v && fabs(real_steer_front_speed)<=v)
        {
            s=1;
        }
        else
        {
            steer_rear_angle=last_steer_rear_angle;
            steer_front_angle=last_steer_front_angle;
        }
    }
    else
    {
        if(tw.linear.x!=0 && tw.linear.y==0 && Twist_angular_z==0)
        {
            steer_rear_speed=tw.linear.x;
            steer_front_speed=tw.linear.x;
        }
        else if (tw.linear.x==0 && tw.linear.y!=0 && Twist_angular_z==0)
        {
            steer_rear_speed=tw.linear.y;
            steer_front_speed=tw.linear.y;
        }
        else if (tw.linear.x==0 && tw.linear.y==0 && Twist_angular_z==0)
        {
            steer_rear_speed=0;
            steer_front_speed=0;
        }
        else
        {
            steer_rear_speed=(tw.linear.x-a*Twist_angular_z)/(2*cos(steer_rear_angle))+(tw.linear.y-b*Twist_angular_z)/(2*sin(steer_rear_angle));
            steer_front_speed=(tw.linear.x+c*Twist_angular_z)/(2*cos(steer_front_angle))+(tw.linear.y+d*Twist_angular_z)/(2*sin(steer_front_angle));
        }
    }
    
    std_msgs::Float64MultiArray steers_angle;  //舵轮控制信息
    std_msgs::Float64MultiArray steers_speed;

    steers_angle.data.resize(2);
    steers_speed.data.resize(2);
    steers_angle.data[0]=steer_rear_angle;    //舵轮控制信息赋值
    steers_angle.data[1]=steer_front_angle;
    steers_speed.data[0]=steer_rear_speed/steer_wheels_radius;
    steers_speed.data[1]=steer_front_speed/steer_wheels_radius;

    position_pub.publish(steers_angle);  //舵轮控制话题发布
    velocity_pub.publish(steers_speed);
    last_steer_rear_angle=steer_rear_angle;
    last_steer_front_angle=steer_front_angle;
}
/* 关节状态控制器话题回调 */
static void joint_state_callback(const sensor_msgs::JointState::ConstPtr& JointState)
{
    //关节状态信息接收
    real_steer_front_angle = JointState->position[0];
    real_steer_front_speed = JointState->velocity[1]*steer_wheels_radius;
    real_steer_rear_angle = JointState->position[2];
    real_steer_rear_speed = JointState->velocity[3]*steer_wheels_radius;
    /* 两舵轮角度达到目标值 */
    if(fabs(real_steer_rear_angle)<=fabs(steer_rear_angle)+ang_mis && fabs(real_steer_rear_angle)>=fabs(steer_rear_angle)-ang_mis && fabs(real_steer_front_angle)<=fabs(steer_front_angle)+ang_mis && fabs(real_steer_front_angle)>=fabs(steer_front_angle)-ang_mis && s==1)
    {
        s=0;
    }
}
/* /robot_pose_ekf/odom 转换为 /motion_control/odom */
static void ekf_odom_do(const geometry_msgs::PoseWithCovarianceStamped::ConstPtr& Pose)
{
    nav_msgs::Odometry motion_control_odom;
    motion_control_odom.header=Pose->header;
    motion_control_odom.child_frame_id = "base_footlink";
    motion_control_odom.pose=Pose->pose;
    motion_control_odom.twist=odom.twist;
    ekf_odom_pub.publish(motion_control_odom);
}
/* 将机器人导出困境 */
static void Recovery_behavior_do(const move_base_msgs::RecoveryStatus::ConstPtr& RecoveryStatus)
{
    static uint8_t ii=0;
    /* 在当前位置重新规划路径 */
    if(ii==0)
    {
        tar_Pose.header.stamp=ros::Time::now();
        new_goal_pub.publish(tar_Pose);
        ii=1;
    }
    /* 发布中间路段目标 */
    else
    {
        uint64_t size=global_Path.poses.size();
        if(size%2==1) size+=1;
        /* 规划的路径长度 */
        uint64_t size_goal=(new_goal_dis*45)<=size ? (new_goal_dis*45) : size/2;
        geometry_msgs::PoseStamped new_Pose=global_Path.poses[size_goal-1];
        new_Pose.header.stamp=ros::Time::now();
        /* 先记录终点位姿 */
        tar_Pose_final=tar_Pose;
        new_goal_pub.publish(new_Pose);
        new_goal_ok=1;
        ii=0;
    }
}
/* 发布新目标帮助机器人到达位置 */
void publish_new_goal(void)
{
    /* 实时位姿 */
    geometry_msgs::TransformStamped tfs=Real_time_pose_acquisition();
    /* 到达中间目标位置 */
    if(tfs.transform.translation.x>=tar_Pose.pose.position.x-(Tar_xe+0.1) && \
       tfs.transform.translation.x<=tar_Pose.pose.position.x+(Tar_xe+0.1) && \
       tfs.transform.translation.y>=tar_Pose.pose.position.y-(Tar_ye+0.1) && \
       tfs.transform.translation.y<=tar_Pose.pose.position.y+(Tar_ye+0.1))
    {
        /* 发布原来目标 */
        tar_Pose_final.header.stamp=ros::Time::now();
        new_goal_pub.publish(tar_Pose_final);
        new_goal_ok=0;
    }
}
/* 保存全局导航路径信息 */
static void global_plan_do(const nav_msgs::Path::ConstPtr& Path)
{
    global_Path=*Path;
}
/* 保存导航最终目标点 */
static void Tar_dir_callback(const geometry_msgs::PoseStamped::ConstPtr& Pose)
{
    tar_Pose=*Pose;
    go_ok=1;
    adjust_ok=0;
    i=0;
    tar_ok=0;

    f=0;
    halt=0;
    halt2=0;
    halt3=0;
    halt4=0;
    control.pid_direct.integral=0;
    control.pid_direct.integral2=0;
    control.pid_locat.integral=0;
    control.pid_locat.integral2=0;

    if(go_start==2) go_start=0;
    if(go_start==1) go_start=2;
}
/* 取消导航目标 */
void cancel_nav_tar(void)
{   
    geometry_msgs::TransformStamped tfs = Real_time_pose_acquisition();
    
    if(tfs.transform.translation.x>=tar_Pose.pose.position.x-Tar_xe && \
       tfs.transform.translation.x<=tar_Pose.pose.position.x+Tar_xe && \
       tfs.transform.translation.y>=tar_Pose.pose.position.y-Tar_ye && \
       tfs.transform.translation.y<=tar_Pose.pose.position.y+Tar_ye)
    {
        actionlib_msgs::GoalID Goal;
        tar_cancel.publish(Goal);
        if(adjust_ok==0) tar_ok=1;

        if(i==0) { ROS_WARN("已取消导航控制"); i=1;}
    }
}
/* odom计算 */
void odom_calculate(void)
{
    geometry_msgs::Quaternion odom_quat;  //四元素信息

    double dt = (current_time - last_time).toSec();
    /* 速度计算 */
    vx=(real_steer_front_speed*cos(real_steer_front_angle)/c+real_steer_rear_speed*cos(real_steer_rear_angle)/a)/(1/a+1/c);
    vy=(real_steer_front_speed*sin(real_steer_front_angle)/d+real_steer_rear_speed*sin(real_steer_rear_angle)/b)/(1/b+1/d);
    vth=((vx-real_steer_rear_speed*cos(real_steer_rear_angle))/a+(real_steer_front_speed*sin(real_steer_front_angle)-vy)/d)/2/2;
    
    double delta_x = (vx * cos(th) - vy * sin(th)) * dt;
    double delta_y = (vx * sin(th) + vy * cos(th)) * dt;
    double delta_th = vth * dt;

    /* 位姿计算 */
    x += delta_x;
    y += delta_y;
    th += delta_th;

    /* 偏航角获取四元素 */
    odom_quat = tf::createQuaternionMsgFromYaw(th);

    /* 里程计坐标转换 */
    // tfs.header.stamp = current_time;
    // tfs.header.frame_id = "odom";
    // tfs.child_frame_id = "base_footlink";
    // tfs.transform.translation.x = x;
    // tfs.transform.translation.y = y;
    // tfs.transform.translation.z = 0.0;
    // tfs.transform.rotation = odom_quat;

    /* 里程计话题赋值 */
    odom.header.stamp = current_time;
    odom.header.frame_id = "odom";
    odom.child_frame_id = "base_footlink";
    odom.pose.pose.position.x = x;
    odom.pose.pose.position.y = y;
    odom.pose.pose.position.z = 0.0;
    odom.pose.pose.orientation = odom_quat;
    odom.twist.twist.linear.x = vx;
    odom.twist.twist.linear.y = vy;
    odom.twist.twist.angular.z = vth;
    if(odom.twist.twist.linear.x == 0 && odom.twist.twist.linear.y==0)
    {
        //静止时:姿态
        odom.pose.covariance[0] = ODOM_POSE_COVARIANCE_STOP[0];
        odom.pose.covariance[7] = ODOM_POSE_COVARIANCE_STOP[1];
        odom.pose.covariance[8] = ODOM_POSE_COVARIANCE_STOP[2];
        odom.pose.covariance[14] = ODOM_POSE_COVARIANCE_STOP[3];
        odom.pose.covariance[21] = ODOM_POSE_COVARIANCE_STOP[4];
        odom.pose.covariance[28] = ODOM_POSE_COVARIANCE_STOP[5];
        odom.pose.covariance[35] = ODOM_POSE_COVARIANCE_STOP[6];
        //静止时:速度
        odom.twist.covariance[0] = ODOM_TWIST_COVARIANCE_STOP[0];
        odom.twist.covariance[7] = ODOM_TWIST_COVARIANCE_STOP[1];
        odom.twist.covariance[8] = ODOM_TWIST_COVARIANCE_STOP[2];
        odom.twist.covariance[14] = ODOM_TWIST_COVARIANCE_STOP[3];
        odom.twist.covariance[21] = ODOM_TWIST_COVARIANCE_STOP[4];
        odom.twist.covariance[28] = ODOM_TWIST_COVARIANCE_STOP[5];
        odom.twist.covariance[35] = ODOM_TWIST_COVARIANCE_STOP[6];
    }
    else
    {
        //移动时:姿态
        odom.pose.covariance[0] = ODOM_POSE_COVARIANCE[0];
        odom.pose.covariance[7] = ODOM_POSE_COVARIANCE[1];
        odom.pose.covariance[14] = ODOM_POSE_COVARIANCE[2];
        odom.pose.covariance[21] = ODOM_POSE_COVARIANCE[3];
        odom.pose.covariance[28] = ODOM_POSE_COVARIANCE[4];
        odom.pose.covariance[35] = ODOM_POSE_COVARIANCE[5];
        //移动时:速度
        odom.twist.covariance[0] = ODOM_TWIST_COVARIANCE[0];
        odom.twist.covariance[7] = ODOM_TWIST_COVARIANCE[1];
        odom.twist.covariance[14] = ODOM_TWIST_COVARIANCE[2];
        odom.twist.covariance[21] = ODOM_TWIST_COVARIANCE[3];
        odom.twist.covariance[28] = ODOM_TWIST_COVARIANCE[4];
        odom.twist.covariance[35] = ODOM_TWIST_COVARIANCE[5];
    }

    /* 里程计及其转换发布 */
    // broadcaster.sendTransform(tfs);        //发布tf里程计坐标变换
    odom_pub.publish(odom);                //发布里程计
}
/* 类配置函数 */
void class_init(ros::NodeHandle& nh)
{
    /* 获取舵轮安装固定信息 */
    ros::param::get("steer_wheel/rear_steer_center_length",rear_steer_center_length);
    ros::param::get("steer_wheel/front_steer_center_length",front_steer_center_length);
    ros::param::get("steer_wheel/rear_steer_regular_angle",rear_steer_regular_angle);
    ros::param::get("steer_wheel/front_steer_regular_angle",front_steer_regular_angle);
    ros::param::get("steer_wheel/steer_wheels_radius",steer_wheels_radius);
    ros::param::get("motion_control/odom_control_frequency",odom_control_frequency);
    ros::param::get("motion_control/v",v);
    ros::param::get("motion_control/ang",ang);
    ros::param::get("motion_control/ang_mis",ang_mis);
    ros::param::get("motion_control/Tar_xe",Tar_xe);
    ros::param::get("/move_base/DWAPlannerROS/max_vel_theta",max_vel_theta);
    ros::param::get("motion_control/new_goal_dis",new_goal_dis);
    a=rear_steer_center_length*sin(rear_steer_regular_angle);
    b=rear_steer_center_length*cos(rear_steer_regular_angle);
    c=front_steer_center_length*sin(front_steer_regular_angle);
    d=front_steer_center_length*cos(front_steer_regular_angle);

    sub = nh.subscribe<geometry_msgs::Twist>("/cmd_vel",100,steer_Msg);
    position_pub = nh.advertise<std_msgs::Float64MultiArray>("/dual_steer_position_controller/command", 100);  
    velocity_pub = nh.advertise<std_msgs::Float64MultiArray>("/dual_steer_velocity_controller/command", 100);
    joint_state_sub = nh.subscribe("/joint_states", 1000,joint_state_callback);
    odom_pub = nh.advertise<nav_msgs::Odometry>("odom", 100);
    ekf_odom_sub = nh.subscribe<geometry_msgs::PoseWithCovarianceStamped>("/robot_pose_ekf/odom",100,ekf_odom_do);
    ekf_odom_pub = nh.advertise<nav_msgs::Odometry>("/motion_control/odom", 100);
    Tar_dir_sub = nh.subscribe<geometry_msgs::PoseStamped>("/move_base_simple/goal",100,Tar_dir_callback);
    tar_cancel = nh.advertise<actionlib_msgs::GoalID>("/move_base/cancel",1);
    static tf2_ros::TransformListener listener(buffer);
    Recovery_behavior_sub = nh.subscribe<move_base_msgs::RecoveryStatus>("/move_base/recovery_status",100,Recovery_behavior_do);
    global_plan_sub = nh.subscribe<nav_msgs::Path>("/move_base/GlobalPlanner/plan",100,global_plan_do);
    new_goal_pub = nh.advertise<geometry_msgs::PoseStamped>("/move_base_simple/goal",1);
}