#!/bin/sh

if [ -n "$DESTDIR" ] ; then
    case $DESTDIR in
        /*) # ok
            ;;
        *)
            /bin/echo "DESTDIR argument must be absolute... "
            /bin/echo "otherwise python's distutils will bork things."
            exit 1
    esac
fi

echo_and_run() { echo "+ $@" ; "$@" ; }

echo_and_run cd "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/src/Dowmload_FeaturePack/navigation-noetic-devel/base_local_planner"

# ensure that Python install destination exists
echo_and_run mkdir -p "$DESTDIR/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install/lib/python3/dist-packages"

# Note that PYTHONPATH is pulled from the environment to support installing
# into one location when some dependencies were installed in another
# location, #123.
echo_and_run /usr/bin/env \
    PYTHONPATH="/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install/lib/python3/dist-packages:/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/lib/python3/dist-packages:$PYTHONPATH" \
    CATKIN_BINARY_DIR="/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build" \
    "/usr/bin/python3" \
    "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/src/Dowmload_FeaturePack/navigation-noetic-devel/base_local_planner/setup.py" \
    egg_info --egg-base /media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/base_local_planner \
    build --build-base "/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/build/Dowmload_FeaturePack/navigation-noetic-devel/base_local_planner" \
    install \
    --root="${DESTDIR-/}" \
    --install-layout=deb --prefix="/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install" --install-scripts="/media/hzw/CHIPFANCIER/ros/new/new/ws_dual_steer1/install/bin"
