#include "modeling/tar_adjust.hpp"

void adjust_class_init(ros::NodeHandle& nh)
{
    ros::param::get("motion_control/x_err",x_err);
    ros::param::get("motion_control/y_err",y_err);
    ros::param::get("motion_control/th_err",th_err);
    ros::param::get("motion_control/tar_adjust_enable",tar_adjust_enable);

    if(tar_adjust_enable==true)
    {
        tar_control = nh.advertise<geometry_msgs::Twist>("/cmd_vel", 200);
    }
}
/* 导航结束后位姿调整 */
void Pose_adjust(void)
{
    double dis,xt,xte,xe,ye,xtp,xtb,fib;
    double out_locat,out_speed,out_direct;
    double gvx,gvy,vxb,vyb,vthb;

    geometry_msgs::TransformStamped tfs = Real_time_pose_acquisition();
    
    xe=tar_Pose.pose.position.x-tfs.transform.translation.x;  //偏差位置x
    ye=tar_Pose.pose.position.y-tfs.transform.translation.y;  //偏差位置y
    
    xtb=getYaw(tfs.transform.rotation);       //现在偏航角
    xtp=getYaw(tar_Pose.pose.orientation);
    xte=xtp-xtb;           //偏差偏航角
    
    /* 调整位置 */
    double vthb1=0,vthb2=0;
    double gvx1=0,gvx2=0,gvy1=0,gvy2=0;
    if(f==0 || f==2)
    {
        if((fabs(xe)>=x_err || fabs(ye)>=y_err))
        {
            control.pid_locat.integral += xe;
            gvx1 = control.pid_locat.integral * control.pid_locat.Ki + odom.twist.twist.linear.x * control.pid_locat.Kd;
            gvx2 = xe * control.pid_locat.Kp;  //命令的速度
            if(fabs(gvx1)<=fabs(gvx2*1.1) && fabs(gvx1)>=fabs(gvx2*0.9) && halt2==0)
            {
                halt2=1;
            }
            if(halt2==0) gvx=gvx1;
            else if(halt2==1) gvx=gvx2;

            control.pid_locat.integral2 += ye;
            gvy1 = control.pid_locat.integral2 * control.pid_locat.Ki + odom.twist.twist.linear.y * control.pid_locat.Kd;
            gvy2 = ye * control.pid_locat.Kp;  //命令的速度
            if(fabs(gvy1)<=fabs(gvy2*1.1) && fabs(gvy1)>=fabs(gvy2*0.9) && halt3==0)
            {
                halt3=1;
            }
            if(halt3==0) gvy=gvy1;
            else if(halt3==1) gvy=gvy2;

            vxb=gvx*cos(xtb)+gvy*sin(xtb);
            vyb=-gvx*sin(xtb)+gvy*cos(xtb);
            vthb=0;
            
            if(i==1){ ROS_WARN("位移调整中......"); i=2; }
        }
        else
        {
            f++;
            control.pid_locat.integral=0;
            control.pid_locat.integral2=0;
            halt2=0;
            halt3=0;
        }
    }
    /* 调整角度 */
    if(f==1 || f==3)
    {
        if(fabs(xte)>=th_err)
        {
            if(fabs(xte)<=M_PI)
            {
                control.pid_direct.integral2 += xte;
                vthb1 = control.pid_direct.integral2 * control.pid_direct.Ki;
                vthb2 = xte * control.pid_direct.Kp;  //命令的速度
            }
            else
            {
                control.pid_direct.integral2 += xte-(2*M_PI);
                vthb1 = control.pid_direct.integral2 * control.pid_direct.Ki;
                vthb2 = (xte-(2*M_PI)) * control.pid_direct.Kp;  //命令的速度
            }
            if(fabs(vthb1)<=fabs(vthb2*1.1) && fabs(vthb1)>=fabs(vthb2*0.9) && halt==0)
            {
                halt=1;
            }
            if(halt==0) vthb=vthb1;
            else if(halt==1) vthb=vthb2;
            vxb=0;
            vyb=0;

            if(i==2) { ROS_WARN("角度调整中......"); i=3; }
        }
        else
        {
            f++;
            halt=0;
            halt2=0;
            halt3=0;
            control.pid_direct.integral2=0;
            control.pid_locat.integral=0;
            control.pid_locat.integral2=0;
        }
    }
    ROS_INFO("\nxe:%f\nye:%f\nxte:%f",xe,ye,xte);
    if(fabs(xte)<=th_err && fabs(xe)<=x_err && fabs(ye)<=y_err)
    {
        ROS_WARN("pid调整结束");
        vthb=0;
        vxb=0;
        vyb=0;
        tar_ok=0;
        go_ok=0;

        f=0;
        halt=0;
        control.pid_direct.integral2=0;
    }
    
    geometry_msgs::Twist Twist;
    Twist.linear.x=vxb;
    Twist.linear.y=vyb;
    Twist.angular.z=vthb;
    Twist.angular.z=Twist.angular.z>max_vel_theta ? max_vel_theta:(Twist.angular.z<-max_vel_theta ? -max_vel_theta:Twist.angular.z);
    tar_control.publish(Twist);
}

static void dyn_reconf_callback(modeling::pose_adjustConfig& config, uint32_t level)
{
    control.pid_locat.Kp=config.pid_locat_Kp;
    control.pid_locat.Ki=config.pid_locat_Ki;
    control.pid_direct.Kp=config.pid_direct_Kp;
    control.pid_direct.Ki=config.pid_direct_Ki;
    ROS_WARN("pid_locat_Kp:%f",control.pid_locat.Kp);
    ROS_WARN("pid_locat_Ki:%f",control.pid_locat.Ki);
    ROS_INFO("pid_direct_Kp:%f",control.pid_direct.Kp);
    ROS_INFO("pid_direct_Ki:%f",control.pid_direct.Ki);
}

void dynamic_reconfigure_add()
{
    // 创建服务器对象
    static dynamic_reconfigure::Server<modeling::pose_adjustConfig> server;
    // 创建回调对象(使用回调函数，打印修改后的参数)
    static dynamic_reconfigure::Server<modeling::pose_adjustConfig>::CallbackType cbType;
    cbType = boost::bind(&dyn_reconf_callback,_1,_2);
    // 服务器对象调用回调对象
    server.setCallback(cbType);
}