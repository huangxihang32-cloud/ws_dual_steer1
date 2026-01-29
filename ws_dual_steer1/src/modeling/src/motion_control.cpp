#include "modeling/motion.hpp"
#include "modeling/tar_adjust.hpp"
#include "modeling/start_adjust.hpp"

int main(int argc, char *argv[])
{
    setlocale(LC_ALL,"");
    ros::init(argc,argv,"motion_control");
    ros::NodeHandle nh;

    class_init(nh);              //odom计算与运动控制
    adjust_class_init(nh);       //导航完成后位姿调整
    dynamic_reconfigure_add();
    start_adjust_init(nh);       //开始导航前方向调整

    ros::Rate r(200);
    while(nh.ok())
    {
        ros::spinOnce();
        current_time = ros::Time::now();

        odom_calculate();       //odom计算
        /* 目标已给定 */
        if(go_ok==1)
        {
            /* 取消导航 */
            if(tar_adjust_enable==true)
            {
                cancel_nav_tar();
            }
            
            /* 到达目标位置附近,位姿调整 */
            if(tar_adjust_enable==true)
            {
                if(tar_ok==1)
                {
                    adjust_ok=1;
                    Pose_adjust();
                }
            }
            /* 导航开始前方向调整 */
            if(start_adjust_open==true)
            {
                if(nav_start==0)
                {
                    start_pose_adjust();
                }
            }
            /* 新目标发布 */
            if(new_goal_ok==1)
            {
                publish_new_goal();
            }
        }
        
        last_time = current_time;
        r.sleep();
    }

    return 0;
}
