# Install script for directory: /media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/src/Dowmload_FeaturePack/Lakibeam1-ROS1-master/lakibeam_ros1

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
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig" TYPE FILE FILES "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/Lakibeam1-ROS1-master/lakibeam_ros1/catkin_generated/installspace/lakibeam1.pc")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/lakibeam1/cmake" TYPE FILE FILES
    "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/Lakibeam1-ROS1-master/lakibeam_ros1/catkin_generated/installspace/lakibeam1Config.cmake"
    "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/Lakibeam1-ROS1-master/lakibeam_ros1/catkin_generated/installspace/lakibeam1Config-version.cmake"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/lakibeam1" TYPE FILE FILES "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/src/Dowmload_FeaturePack/Lakibeam1-ROS1-master/lakibeam_ros1/package.xml")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_scan_node" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_scan_node")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_scan_node"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/lakibeam1" TYPE EXECUTABLE FILES "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/devel/lib/lakibeam1/lakibeam1_scan_node")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_scan_node" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_scan_node")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_scan_node"
         OLD_RPATH "/opt/ros/noetic/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_scan_node")
    endif()
  endif()
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_pcd_node" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_pcd_node")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_pcd_node"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/lakibeam1" TYPE EXECUTABLE FILES "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/devel/lib/lakibeam1/lakibeam1_pcd_node")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_pcd_node" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_pcd_node")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_pcd_node"
         OLD_RPATH "/opt/ros/noetic/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/lakibeam1/lakibeam1_pcd_node")
    endif()
  endif()
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/lakibeam1" TYPE DIRECTORY FILES
    "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/src/Dowmload_FeaturePack/Lakibeam1-ROS1-master/lakibeam_ros1/launch"
    "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/src/Dowmload_FeaturePack/Lakibeam1-ROS1-master/lakibeam_ros1/rviz"
    USE_SOURCE_PERMISSIONS)
endif()

