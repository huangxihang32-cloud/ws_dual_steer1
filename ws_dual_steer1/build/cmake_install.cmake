# Install script for directory: /media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/src

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "1")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  
      if (NOT EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}")
        file(MAKE_DIRECTORY "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}")
      endif()
      if (NOT EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/.catkin")
        file(WRITE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/.catkin" "")
      endif()
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install/_setup_util.py")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
file(INSTALL DESTINATION "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install" TYPE PROGRAM FILES "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/catkin_generated/installspace/_setup_util.py")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install/env.sh")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
file(INSTALL DESTINATION "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install" TYPE PROGRAM FILES "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/catkin_generated/installspace/env.sh")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install/setup.bash;/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install/local_setup.bash")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
file(INSTALL DESTINATION "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install" TYPE FILE FILES
    "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/catkin_generated/installspace/setup.bash"
    "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/catkin_generated/installspace/local_setup.bash"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install/setup.sh;/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install/local_setup.sh")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
file(INSTALL DESTINATION "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install" TYPE FILE FILES
    "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/catkin_generated/installspace/setup.sh"
    "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/catkin_generated/installspace/local_setup.sh"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install/setup.zsh;/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install/local_setup.zsh")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
file(INSTALL DESTINATION "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install" TYPE FILE FILES
    "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/catkin_generated/installspace/setup.zsh"
    "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/catkin_generated/installspace/local_setup.zsh"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install/.rosinstall")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
file(INSTALL DESTINATION "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install" TYPE FILE FILES "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/catkin_generated/installspace/.rosinstall")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for each subdirectory.
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/gtest/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/navigation/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/map_server/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/fdilink_ahrs_ROS1/fdilink_ahrs/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/Lakibeam1-ROS1-master/lakibeam_ros1/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/robot_pose_ekf-master/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/amcl/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/fake_localization/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/robot_localization-noetic-devel/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/voxel_grid/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/costmap_2d/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/nav_core/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/base_local_planner/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/carrot_planner/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/clear_costmap_recovery/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/dwa_local_planner/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/move_slow_and_clear/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/navfn/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/global_planner/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/rotate_recovery/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/move_base/cmake_install.cmake")
  include("/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/modeling/cmake_install.cmake")

endif()

if(CMAKE_INSTALL_COMPONENT)
  set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INSTALL_COMPONENT}.txt")
else()
  set(CMAKE_INSTALL_MANIFEST "install_manifest.txt")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
file(WRITE "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/${CMAKE_INSTALL_MANIFEST}"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
