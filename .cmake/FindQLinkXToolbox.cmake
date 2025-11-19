# FindQLinkXToolbox.cmake - 查找QLinkXToolbox库的CMake模块
#
# 这个模块用于查找QLinkXToolbox库及其组件
#
# 用法:
#   find_package(QLinkXToolbox [REQUIRED] [COMPONENTS Shared Backend])
#
# 定义变量:
#   QLinkXToolbox_FOUND - 如果找到库则为TRUE
#   QLinkXToolbox_INCLUDE_DIRS - 包含目录
#   QLinkXToolbox_LIBRARIES - 库文件
#   QLinkXToolbox_VERSION - 版本号
#
# 导入目标:
#   QLinkXToolbox::Shared - Shared库目标
#   QLinkXToolbox::Backend - Backend库目标

# 设置版本
set(QLinkXToolbox_VERSION_MAJOR 1)
set(QLinkXToolbox_VERSION_MINOR 0)
set(QLinkXToolbox_VERSION_PATCH 0)
set(QLinkXToolbox_VERSION "${QLinkXToolbox_VERSION_MAJOR}.${QLinkXToolbox_VERSION_MINOR}.${QLinkXToolbox_VERSION_PATCH}")

# 在构建时，我们直接设置包为找到状态，因为子库会在同一个构建中
# 这样可以避免循环依赖问题
if(NOT QLinkXToolbox_FOUND)
    # 检查是否在同一个项目中构建
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../CMakeLists.txt")
        # 在同一个项目中，直接设置找到状态
        set(QLinkXToolbox_FOUND TRUE)
        set(QLinkXToolbox_CMAKE_DIR ${CMAKE_CURRENT_BINARY_DIR})
    else()
        # 如果不在同一个项目中，则查找安装的包
        find_path(QLinkXToolbox_CMAKE_DIR
            NAMES QLinkXToolboxConfig.cmake
            PATHS
                ${CMAKE_CURRENT_SOURCE_DIR}/.cmake
                ${CMAKE_CURRENT_SOURCE_DIR}/../.cmake
                ${CMAKE_INSTALL_PREFIX}/lib/cmake/QLinkXToolbox
                /usr/lib/cmake/QLinkXToolbox
                /usr/local/lib/cmake/QLinkXToolbox
            DOC "QLinkXToolbox CMake配置文件目录"
        )
        
        if(QLinkXToolbox_CMAKE_DIR)
            include("${QLinkXToolbox_CMAKE_DIR}/QLinkXToolboxConfig.cmake")
            set(QLinkXToolbox_FOUND TRUE)
        else()
            set(QLinkXToolbox_FOUND FALSE)
            if(QLinkXToolbox_FIND_REQUIRED)
                message(FATAL_ERROR "Could not find QLinkXToolbox")
            endif()
        endif()
    endif()
endif()

# 如果找到包，设置相关变量
if(QLinkXToolbox_FOUND)
    # 设置包含目录
    set(QLinkXToolbox_INCLUDE_DIRS
        ${CMAKE_CURRENT_SOURCE_DIR}/shared
        ${CMAKE_CURRENT_SOURCE_DIR}/backend
    )
    
    # 设置库文件
    set(QLinkXToolbox_LIBRARIES
        QLinkXToolbox::QLinkXToolboxShared
        QLinkXToolbox::QLinkXToolboxBackend
    )
    
    # 在构建时，我们不需要检查目标是否存在，因为目标会在后续构建过程中创建
    # 只有在安装后使用时才需要检查目标
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../CMakeLists.txt")
        # 处理组件（仅在安装后使用时检查）
        foreach(COMPONENT ${QLinkXToolbox_FIND_COMPONENTS})
            if(COMPONENT STREQUAL "Shared")
                if(NOT TARGET QLinkXToolbox::QLinkXToolboxShared)
                    set(QLinkXToolbox_Shared_NOT_FOUND TRUE)
                else()
                    set(QLinkXToolbox_Shared_FOUND TRUE)
                endif()
            elseif(COMPONENT STREQUAL "Backend")
                if(NOT TARGET QLinkXToolbox::QLinkXToolboxBackend)
                    set(QLinkXToolbox_Backend_NOT_FOUND TRUE)
                else()
                    set(QLinkXToolbox_Backend_FOUND TRUE)
                endif()
            else()
                message(WARNING "Unknown component: ${COMPONENT}")
            endif()
        endforeach()
        
        # 检查是否所有请求的组件都找到了
        if(QLinkXToolbox_Shared_NOT_FOUND OR QLinkXToolbox_Backend_NOT_FOUND)
            set(QLinkXToolbox_FOUND FALSE)
            if(QLinkXToolbox_FIND_REQUIRED)
                message(FATAL_ERROR "Could not find all requested QLinkXToolbox components")
            endif()
        endif()
    else()
        # 在构建时，直接设置组件为找到状态
        foreach(COMPONENT ${QLinkXToolbox_FIND_COMPONENTS})
            if(COMPONENT STREQUAL "Shared")
                set(QLinkXToolbox_Shared_FOUND TRUE)
                # 在构建时创建别名目标
                if(NOT TARGET QLinkXToolbox::Shared)
                    add_library(QLinkXToolbox::Shared INTERFACE IMPORTED)
                    set_target_properties(QLinkXToolbox::Shared PROPERTIES
                        INTERFACE_LINK_LIBRARIES QLinkXToolbox::QLinkXToolboxShared
                    )
                endif()
            elseif(COMPONENT STREQUAL "Backend")
                set(QLinkXToolbox_Backend_FOUND TRUE)
                # 在构建时创建别名目标
                if(NOT TARGET QLinkXToolbox::Backend)
                    add_library(QLinkXToolbox::Backend INTERFACE IMPORTED)
                    set_target_properties(QLinkXToolbox::Backend PROPERTIES
                        INTERFACE_LINK_LIBRARIES QLinkXToolbox::QLinkXToolboxBackend
                    )
                endif()
            endif()
        endforeach()
    endif()
endif()

# 处理包标准变量
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(QLinkXToolbox
    REQUIRED_VARS QLinkXToolbox_CMAKE_DIR
    VERSION_VAR QLinkXToolbox_VERSION
    HANDLE_COMPONENTS
)

# 标记为高级变量
mark_as_advanced(
    QLinkXToolbox_CMAKE_DIR
    QLinkXToolbox_INCLUDE_DIRS
    QLinkXToolbox_LIBRARIES
)