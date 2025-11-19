# GLinkX Toolbox Test Suite
# CMake configuration for all test projects

cmake_minimum_required(VERSION 3.16)
project(GLinkXToolboxTests VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找Qt6组件
find_package(Qt6 REQUIRED COMPONENTS Core Test)

# 查找项目库
# find_package(QLinkXToolboxShared REQUIRED)
# find_package(QLinkXToolboxBackend REQUIRED)
# find_package(QLinkXToolboxFrontend REQUIRED)


# 启用测试
enable_testing()

# 添加子目录
if(BUILD_GLINKTOOLBOX_SHARED)
    add_subdirectory(shared)
endif()

if(BUILD_GLINKTOOLBOX_BACKEND)
    add_subdirectory(backend)
endif()

if(BUILD_GLINKTOOLBOX_FRONTEND)
    add_subdirectory(frontend)
endif()


# 打印配置信息
message(STATUS "GLinkX Toolbox Test Suite Configuration:")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Qt Version: ${Qt6_VERSION}")
message(STATUS "  Test Directories: backend, frontend, shared")
