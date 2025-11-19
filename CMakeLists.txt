cmake_minimum_required(VERSION 3.16)
project(QLinkXToolbox)

# 编译选项控制
option(BUILD_GLINKTOOLBOX_SHARED "Build shared library." ON)
option(BUILD_GLINKTOOLBOX_BACKEND "Build backend library." OFF)
option(BUILD_GLINKTOOLBOX_FRONTEND "Build frontend library." ON)
option(BUILD_GLINKTOOLBOX_TESTS "Build tests." OFF)
option(BUILD_GLINKTOOLBOX_APP "Build application." ON)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Quick SerialPort Bluetooth Charts)

if (BUILD_GLINKTOOLBOX_SHARED)
add_subdirectory(shared)
endif()

if (BUILD_GLINKTOOLBOX_BACKEND)
add_subdirectory(backend)
endif()

if (BUILD_GLINKTOOLBOX_FRONTEND)
add_subdirectory(frontend)
endif()

if (BUILD_GLINKTOOLBOX_TESTS)
add_subdirectory(tests)
endif()

if (BUILD_GLINKTOOLBOX_APP)
add_subdirectory(app)
endif()



