# GLinkX Toolbox Shared Library
# CMake configuration for shared utilities and configurations

cmake_minimum_required(VERSION 3.16)
project(QLinkXToolboxShared VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 查找Qt6组件
find_package(Qt6 REQUIRED COMPONENTS Core)

set(YAML_CPP_BUILD_TOOLS OFF)
include(FetchContent)
FetchContent_Declare(
    yaml-cpp
    GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
    GIT_TAG 0.8.0
)
FetchContent_MakeAvailable(yaml-cpp)

# 设置源文件
set(SHARED_SOURCES
    config/QLinkAppConfig.cpp
    config/QLinkConfigManager.cpp
    config/YamlConfig.cpp
    types/QLinkSharedTypes.cpp
)

# 设置头文件
set(SHARED_HEADERS
    config/QLinkAppConfig.h
    config/QLinkConfigManager.h
    config/YamlConfig.h
    types/QLinkSharedTypes.h
)

set(SHARED_INCLUDE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/config/
    ${CMAKE_CURRENT_SOURCE_DIR}/types/
)

# 创建静态库
add_library(QLinkXToolboxShared SHARED ${SHARED_SOURCES} ${SHARED_HEADERS})

# 创建别名目标
add_library(QLinkXToolbox::Shared ALIAS QLinkXToolboxShared)

target_compile_definitions(QLinkXToolboxShared PRIVATE 
    QLINKXTOOLBOX_SHARED_LIB
)

# 链接Qt库
target_link_libraries(QLinkXToolboxShared
    PUBLIC
        Qt6::Core
        yaml-cpp::yaml-cpp)

# 设置包含目录 - 共享给外部使用
target_include_directories(QLinkXToolboxShared PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/config>  # 编译时的路径
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/types>
)


# 设置输出属性
set_target_properties(QLinkXToolboxShared PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# 安装配置
install(TARGETS QLinkXToolboxShared
    EXPORT QLinkXToolboxSharedTargets
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
    INCLUDES DESTINATION include
)

# 如果 yaml-cpp 是通过 FetchContent 引入的，需要确保它也被正确导出
if(TARGET yaml-cpp)
    # 将 yaml-cpp 添加到导出集中
    install(TARGETS yaml-cpp
        EXPORT QLinkXToolboxSharedTargets
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
        RUNTIME DESTINATION bin
        INCLUDES DESTINATION include
    )
endif()

# 安装头文件
install(DIRECTORY 
    config/
    types/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)

# 导出目标
install(EXPORT QLinkXToolboxSharedTargets
    FILE QLinkXToolboxSharedTargets.cmake
    NAMESPACE QLinkXToolbox::
    DESTINATION lib/cmake/QLinkXToolbox
)

# 创建导出目标集
export(EXPORT QLinkXToolboxSharedTargets
    FILE ${CMAKE_BINARY_DIR}/QLinkXToolboxSharedTargets.cmake
    NAMESPACE QLinkXToolbox::
)


# 打印配置信息
message(STATUS "===========================================================")
message(STATUS "GLinkX Shared Library Configuration:")
message(STATUS "===========================================================")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Qt Version: ${Qt6_VERSION}")
message(STATUS "  Source Files: ${SHARED_SOURCES}")
message(STATUS "  Header Files: ${SHARED_HEADERS}")
message(STATUS "  Output Directory: ${CMAKE_BINARY_DIR}/lib")
message(STATUS "===========================================================")