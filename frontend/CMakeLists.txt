# GLinkX Toolbox Frontend Library
# CMake configuration for frontend QML/C++ components

cmake_minimum_required(VERSION 3.16)
project(QLinkXToolboxFrontend VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 自动处理Qt的moc、uic、rcc
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 查找Qt6组件
find_package(Qt6 REQUIRED COMPONENTS Core Quick)
find_package(HuskarUI REQUIRED)


# 设置包含目录
set(FRONTEND_INCLUDE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/cpp/main
    ${CMAKE_CURRENT_SOURCE_DIR}/cpp/bridge
    ${CMAKE_CURRENT_SOURCE_DIR}/cpp/controllers
    ${CMAKE_CURRENT_SOURCE_DIR}/cpp/models
)

# 设置源文件
set(FRONTEND_SOURCES
    cpp/main/QLinkQmlInitialize.cpp
    cpp/bridge/QLinkEventDispatcher.cpp
    cpp/bridge/QLinkQmlBridge.cpp
    cpp/bridge/QLinkServiceProxy.cpp
    cpp/controllers/QLinkBluetoothController.cpp
    cpp/controllers/QLinkSerialController.cpp
    cpp/models/QLinkDeviceListModel.cpp
    cpp/models/QLinkQmlDataModel.cpp
    cpp/controllers/RemixIcon.cpp
)

set(FRONTEND_HEADERS
    cpp/main/QLinkQmlInitialize.h
    cpp/bridge/QLinkEventDispatcher.h
    cpp/bridge/QLinkQmlBridge.h
    cpp/bridge/QLinkServiceProxy.h
    cpp/controllers/QLinkBluetoothController.h
    cpp/controllers/QLinkSerialController.h
    cpp/models/QLinkDeviceListModel.h
    cpp/models/QLinkQmlDataModel.h
    cpp/controllers/RemixIcon.h
)

# 设置QML文件
set(QML_FILES
    qml/main.qml
    qml/ApplicationGlobal.qml
    qml/components/QLinkCommunicationPanel.qml
    qml/components/QLinkDataChart.qml
    qml/components/QLinkDeviceList.qml
    qml/components/QLinkRealTimeChart.qml
    qml/components/QLinkStatusDisplay.qml
    qml/components/AntLineChart.qml

    qml/pages/QLinkHomePage.qml
    qml/pages/QLinkBluetoothPage.qml
    qml/pages/QLinkDashboardPage.qml
    qml/pages/QLinkDataPage.qml
    qml/pages/QLinkSerialPage.qml

    qml/pages/QLinkAboutPage.qml
    qml/pages/QLinkSettingsPage.qml

)

include_directories(${FRONTEND_INCLUDE_DIRS})

# 创建共享库
add_library(QLinkXToolboxFrontend SHARED
    ${FRONTEND_SOURCES}
    ${FRONTEND_HEADERS}
)

add_library(QLinkXToolbox::Frontend ALIAS QLinkXToolboxFrontend)

set(GLINKXTOOLBOX_PLUGIN_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/GLinkXToolbox/qml/GLinkXToolbox)

# 使用qt_add_qml_module创建QML模块
qt_add_qml_module(QLinkXToolboxFrontend
    URI "GLinkXToolbox"
    VERSION "1.0"
    DESIGNER_SUPPORTED
    PLUGIN_TARGET QLinkXToolboxFrontendPlugin
    RESOURCE_PREFIX "/"
    TYPEINFO "plugins.qmltypes"
    OUTPUT_DIRECTORY ${GLINKXTOOLBOX_PLUGIN_OUTPUT_DIRECTORY}
    QML_FILES
        ${QML_FILES}
    SOURCES
        ${FRONTEND_SOURCES}
        ${FRONTEND_HEADERS}
    NO_GENERATE_PLUGIN_SOURCE
)

qt_add_resources(${PROJECT_NAME} "images"
    PREFIX "/GLinkXToolbox"
    BASE "resources/images"
    FILES
        resources/images/icons/favicon.ico
)

qt_add_resources(${PROJECT_NAME} "fonts"
    PREFIX "/GLinkXToolbox"
    BASE "resources"
    FILES
        resources/fonts/remixicon.ttf
)

# 设置目标属性
set_target_properties(QLinkXToolboxFrontend PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    OUTPUT_NAME "QLinkXToolboxFrontend"
    VERSION "${PROJECT_VERSION}"
    SOVERSION "1"
    MACOSX_BUNDLE_BUNDLE_NAME "QLinkXToolboxFrontend"
    MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
    MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}"
)

target_compile_definitions(QLinkXToolboxFrontend PRIVATE
    QLINKXTOOLBOX_FRONTEND_LIB
)

# 设置包含目录
target_include_directories(QLinkXToolboxFrontend PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/cpp>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/cpp/main>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/cpp/bridge>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/cpp/controllers>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/cpp/models>
    $<INSTALL_INTERFACE:include>
)

# 链接Qt库和后端库
target_link_libraries(QLinkXToolboxFrontend PUBLIC
    Qt6::Core
    Qt6::Quick
)

HuskarUI_setup_target(QLinkXToolboxFrontend)

# 如果后端库存在，链接它们
if (BUILD_GLINKTOOLBOX_SHARED)
    target_link_libraries(QLinkXToolboxFrontend PUBLIC QLinkXToolbox::Shared)
endif()

if (BUILD_GLINKTOOLBOX_BACKEND)
    target_link_libraries(QLinkXToolboxFrontend PUBLIC QLinkXToolbox::Backend)
endif()

# 设置编译器选项
if(MSVC)
    target_compile_options(QLinkXToolboxFrontend PRIVATE
        /W4
        # /WX
        /permissive-
    )
    # 设置MSVC运行时库
    # if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    #     target_compile_options(QLinkXToolboxFrontend PRIVATE /MTd)
    # else()
    #     target_compile_options(QLinkXToolboxFrontend PRIVATE /MT)
    # endif()
else()
    target_compile_options(QLinkXToolboxFrontend PRIVATE
        -Wall
        -Wextra
        -Werror
        -fPIC
    )
endif()

# 设置预处理器定义
target_compile_definitions(QLinkXToolboxFrontend PRIVATE
    QLINK_FRONTEND_LIBRARY
    $<$<CONFIG:Debug>:QT_QML_DEBUG>
)

# 在Windows上设置导出宏
if(WIN32)
    target_compile_definitions(QLinkXToolboxFrontend PRIVATE
        QLINKXTOOLBOXFRONTEND_LIBRARY
    )
endif()

# 安装配置
install(TARGETS QLinkXToolboxFrontend
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
    INCLUDES DESTINATION include/QLinkXToolboxFrontend
)

# 安装头文件
install(DIRECTORY
    cpp/
    DESTINATION include/QLinkXToolboxFrontend
    FILES_MATCHING
    PATTERN "*.h"
    PATTERN "*.hpp"
)

# 安装QML文件
install(DIRECTORY
    qml/
    DESTINATION qml/GLinkXToolbox
)

# 安装QML模块描述文件（如果生成了qmldir文件）
install(FILES
    ${CMAKE_BINARY_DIR}/qmldir
    DESTINATION qml/GLinkXToolbox
    OPTIONAL
)

# 设置输出目录
set_target_properties(QLinkXToolboxFrontend PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)

# 创建必要的输出目录
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 打印配置信息
message(STATUS "==========================================")
message(STATUS "GLinkX Frontend Library Configuration")
message(STATUS "==========================================")
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Qt Version: ${Qt6_VERSION}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "Source Directory: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "Binary Directory: ${CMAKE_BINARY_DIR}")
message(STATUS "Output Directory: ${CMAKE_BINARY_DIR}/lib")
message(STATUS "QML Files: ${QML_FILES} files")
message(STATUS "Source Files: ${FRONTEND_SOURCES} files")
message(STATUS "Include Directories: ${FRONTEND_INCLUDE_DIRS}")
message(STATUS "==========================================")

# 添加自定义目标用于清理
add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/bin
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/lib
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/CMakeFiles
    COMMENT "Cleaning all build outputs"
)

# 显示构建完成信息
message(STATUS "QLinkXToolboxFrontend configured successfully!")
message(STATUS "Use 'cmake --build .' to build the library")
message(STATUS "Use 'cmake --install .' to install the library")
