#include "modeling/start_adjust.hpp"
/* 获取全局路径规划中导航开始的方向 */
static void global_plan_callback(const nav_msgs::Path::ConstPtr& Path)
{
    g_yaw=getYaw(Path->poses[10].pose.orientation);

    nav_start=0;
}
/* 导航开始前方向调整 */
void start_pose_adjust(void)
{
    double xtb;
    static ros::Time start_current_time,start_last_time;
    double timee;

    if(go_start==0)
    {
        if(fabs(odom.twist.twist.linear.x)>=0.005 || fabs(odom.twist.twist.linear.y)>=0.005 || fabs(odom.twist.twist.angular.z)>=0.052359878)
        {
            start_current_time = ros::Time::now();
            timee = (start_current_time - start_last_time).toSec();

            if(odom.twist.twist.linear.x!=0)
            start_vxb = \
            odom.twist.twist.linear.x - start_acc * timee * odom.twist.twist.linear.x /\
            pow(pow(odom.twist.twist.linear.x,2)+pow(odom.twist.twist.linear.y,2),0.5);

            if(odom.twist.twist.linear.y!=0)
            start_vyb = \
            odom.twist.twist.linear.y - start_acc * timee * odom.twist.twist.linear.y/\
            pow(pow(odom.twist.twist.linear.x,2)+pow(odom.twist.twist.linear.y,2),0.5);

            if(odom.twist.twist.angular.z!=0)
            start_vthb = odom.twist.twist.angular.z - start_angle_acc * timee;

            if(fabs(odom.twist.twist.linear.x)<=0.01) start_vxb=0;
            if(fabs(odom.twist.twist.linear.y)<=0.01) start_vyb=0;
            if(fabs(odom.twist.twist.angular.z)<=0.052359878) start_vthb=0;

            start_last_time = start_current_time;
        }
        else
        {
            go_start=1;
            new_goal_pub.publish(tar_Pose);
            control.pid_direct.integral=0;
        }
    }
    
    if(go_start==2)
    {
        geometry_msgs::TransformStamped tfs = Real_time_pose_acquisition();  //实时位姿

        xtb=getYaw(tfs.transform.rotation);     //偏航角

        gxte=g_yaw-xtb;                         //偏差偏航角

        double start_vthb1=0,start_vthb2=0;
        if(fabs(gxte)<=M_PI)
        {
            control.pid_direct.integral += gxte;
            start_vthb1 = control.pid_direct.integral * control.pid_direct.Ki;
            start_vthb2 = gxte * control.pid_direct.Kp;  //命令的速度
        }
        else
        {
            control.pid_direct.integral += gxte-(2*M_PI);
            start_vthb1 = control.pid_direct.integral * control.pid_direct.Ki;
            start_vthb2=(gxte-(2*M_PI))*control.pid_direct.Kp;  //命令的速度
        }
        if( ( start_vthb1<=start_vthb2*1.1 && start_vthb1>=start_vthb2*0.9 )\
        || ( start_vthb1>=start_vthb2*1.1 && start_vthb1<=start_vthb2*0.9 )  && halt4==0)
        {
            halt4=1;
        }
        if(halt4==0) start_vthb=start_vthb1;
        else if(halt4==1) start_vthb=start_vthb2;
        start_vxb=0;
        start_vyb=0;

        if(gxte>=-xt_err && gxte<=xt_err)       //调整精度
        {
            nav_start=1;
            start_vthb=0;
            start_vxb=0;
            start_vyb=0;

            halt4=0;
            control.pid_direct.integral=0;
        }
    }
}

void start_adjust_init(ros::NodeHandle& nh)
{
    ros::param::get("motion_control/xt_err",xt_err);
    ros::param::get("motion_control/start_adjust_open",start_adjust_open);
    ros::param::get("motion_control/start_acc",start_acc);
    ros::param::get("motion_control/start_angle_acc",start_angle_acc);

    if(start_adjust_open==true)
    {
        global_plan = nh.subscribe<nav_msgs::Path>("/move_base/GlobalPlanner/plan",100,global_plan_callback);
    }
}