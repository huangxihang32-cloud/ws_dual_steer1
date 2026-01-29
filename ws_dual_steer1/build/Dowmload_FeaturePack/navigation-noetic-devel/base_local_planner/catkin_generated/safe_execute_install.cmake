execute_process(COMMAND "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/base_local_planner/catkin_generated/python_distutils_install.sh" RESULT_VARIABLE res)

if(NOT res EQUAL 0)
  message(FATAL_ERROR "execute_process(/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/base_local_planner/catkin_generated/python_distutils_install.sh) returned error code ")
endif()
