# GLinkX Toolbox Application
# CMake configuration for application

cmake_minimum_required(VERSION 3.16)
project(QLinkXToolboxApplication VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 自动处理Qt的moc、uic、rcc
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 查找Qt6组件
find_package(Qt6 REQUIRED COMPONENTS Core)

# 设置源文件
set(APPLICATION_SOURCES
    main.cpp
)

# 设置头文件
set(APPLICATION_HEADERS
)

# 包含目录
set(APPLICATION_INCLUDE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/
)

# 创建可执行文件
add_executable(QLinkXToolboxApplication 
    ${APPLICATION_SOURCES} 
    ${APPLICATION_HEADERS}
)

# 设置目标属性
set_target_properties(QLinkXToolboxApplication PROPERTIES
    OUTPUT_NAME "QLinkXToolbox"
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_BUNDLE_NAME "QLinkXToolbox"
    MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
    MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}"
    MACOSX_BUNDLE_COPYRIGHT "Copyright © 2024 GLinkX Toolbox. All rights reserved."
)

# 设置包含目录
target_include_directories(QLinkXToolboxApplication PUBLIC
    ${APPLICATION_INCLUDE_DIRS}
)

# 链接Qt核心库
target_link_libraries(QLinkXToolboxApplication 
    Qt6::Core
)

# 条件链接其他库
if (BUILD_GLINKTOOLBOX_SHARED)
    target_link_libraries(QLinkXToolboxApplication QLinkXToolbox::Shared)
    message(STATUS "Linking with QLinkXToolbox Shared library")
endif()

if (BUILD_GLINKTOOLBOX_BACKEND)
    target_link_libraries(QLinkXToolboxApplication QLinkXToolbox::Backend)
    message(STATUS "Linking with QLinkXToolbox Backend library")
endif()

if (BUILD_GLINKTOOLBOX_FRONTEND)
    set(QML_IMPORT_BUILD_PATH "${CMAKE_BINARY_DIR}/GLinkXToolbox/qml")

    set(ENV{QML_IMPORT_PATH} "${QML_IMPORT_BUILD_PATH}")
    set(ENV{QML2_IMPORT_PATH} "${QML_IMPORT_BUILD_PATH}")

    set(QML_IMPORT_PATH "${QML_IMPORT_BUILD_PATH}" CACHE STRING "QML import paths")

    set_target_properties(QLinkXToolboxApplication PROPERTIES
        ENVIRONMENT "QML_IMPORT_PATH=${QML_IMPORT_BUILD_PATH}"
        ENVIRONMENT "QML2_IMPORT_PATH=${QML_IMPORT_BUILD_PATH}"
    )

    set_property(TARGET QLinkXToolboxApplication PROPERTY
        QT_QML_IMPORT_PATH "${QML_IMPORT_BUILD_PATH}"
    )
            
            # 添加 QML 模块路径
    target_compile_definitions(QLinkXToolboxApplication PRIVATE
        -DQML_IMPORT_PATH="${QML_IMPORT_BUILD_PATH}"
    )

    if(Qt6_FOUND)
        target_compile_definitions(QLinkXToolboxApplication PRIVATE
            -DQML_IMPORT_PATH_GLINKXTOOLBOX="${QML_IMPORT_BUILD_PATH}"
        )
    endif()

    target_link_libraries(QLinkXToolboxApplication QLinkXToolbox::Frontend)
    message(STATUS "Linking with QLinkXToolbox Frontend library")
endif()

# 设置编译器选项
if(MSVC)
    target_compile_options(QLinkXToolboxApplication PRIVATE 
        /W4
        /WX
        /permissive-
    )
    # 设置MSVC运行时库
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_compile_options(QLinkXToolboxApplication PRIVATE /MDd)
    else()
        target_compile_options(QLinkXToolboxApplication PRIVATE /MD)
    endif()
else()
    target_compile_options(QLinkXToolboxApplication PRIVATE 
        -Wall
        -Wextra
        -Werror
    )
endif()

# 设置预处理器定义
target_compile_definitions(QLinkXToolboxApplication PRIVATE 
    $<$<CONFIG:Debug>:QT_DEBUG>
    $<$<CONFIG:Debug>:QT_QML_DEBUG>
    $<$<CONFIG:Release>:QT_NO_DEBUG>
    $<$<CONFIG:Release>:QT_NO_WARNING_OUTPUT>
)

# 在Windows上设置子系统
if(WIN32)
    target_compile_definitions(QLinkXToolboxApplication PRIVATE
        UNICODE
        _UNICODE
    )
endif()

# 设置输出目录
set_target_properties(QLinkXToolboxApplication PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)

# 创建必要的输出目录
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 安装配置
install(TARGETS QLinkXToolboxApplication
    RUNTIME DESTINATION bin
    BUNDLE DESTINATION bin
)

# 安装应用程序配置文件（如果存在）
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/config")
    install(DIRECTORY config/ DESTINATION etc/QLinkXToolbox)
endif()

# 安装文档文件（如果存在）
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/docs")
    install(DIRECTORY docs/ DESTINATION share/doc/QLinkXToolbox)
endif()

# 资源文件处理（如果有qrc文件）
file(GLOB_RECURSE QRC_FILES "*.qrc")
if(QRC_FILES)
    qt_add_resources(APPLICATION_RESOURCES ${QRC_FILES})
    target_sources(QLinkXToolboxApplication PRIVATE ${APPLICATION_RESOURCES})
endif()

# 翻译文件处理（如果有ts文件）
file(GLOB_RECURSE TS_FILES "*.ts")
if(TS_FILES)
    qt_add_translation(QM_FILES ${TS_FILES})
    target_sources(QLinkXToolboxApplication PRIVATE ${QM_FILES})
endif()

# 打印配置信息
message(STATUS "==========================================")
message(STATUS "GLinkX Toolbox Application Configuration")
message(STATUS "==========================================")
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Qt Version: ${Qt6_VERSION}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "Source Files: ${APPLICATION_SOURCES} files")
message(STATUS "Output Directory: ${CMAKE_BINARY_DIR}/bin")
message(STATUS "Linking with Shared: ${BUILD_GLINKTOOLBOX_SHARED}")
message(STATUS "Linking with Backend: ${BUILD_GLINKTOOLBOX_BACKEND}")
message(STATUS "Linking with Frontend: ${BUILD_GLINKTOOLBOX_FRONTEND}")
message(STATUS "==========================================")

# 添加自定义目标用于清理
add_custom_target(clean-app
    COMMAND ${CMAKE_COMMAND} -E remove $<TARGET_FILE:QLinkXToolboxApplication>
    COMMENT "Cleaning application executable"
)

# 显示构建完成信息
message(STATUS "QLinkXToolboxApplication configured successfully!")
message(STATUS "Use 'cmake --build .' to build the application")
message(STATUS "Use 'cmake --install .' to install the application")
