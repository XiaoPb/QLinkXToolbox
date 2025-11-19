# GLinkX Toolbox Backend Library
# CMake configuration for backend services library

cmake_minimum_required(VERSION 3.16)
project(QLinkXToolboxBackend VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 查找Qt6组件
find_package(Qt6 REQUIRED COMPONENTS Core)

# 设置源文件
set(BACKEND_SOURCES
    services/QLinkBackendService.cpp
    services/QLinkDataService.cpp
    communication/QLinkCommunicationFactory.cpp
    communication/QLinkCommunicationManager.cpp
    communication/QLinkProtocolsManager.cpp
    communication/registry/QLinkCommunicationRegistry.cpp
    communication/interfaces/QLinkCommunicationInterface.cpp
    communication/interfaces/QLinkProtocolsInterface.cpp
    data/models/QLinkDataModel.cpp
    data/models/QLinkTimeSeriesModel.cpp
    data/pipeline/QLinkDataBatcher.cpp
    data/pipeline/QLinkDataPipeline.cpp
    data/processors/QLinkBluetoothProcessor.cpp
    data/processors/QLinkSerialProcessor.cpp
    data/storage/QLinkDataStorage.cpp
    core/utils/QLinkConfigManager.cpp
    core/utils/QLinkLogger.cpp
    core/types/QLinkCommunicationTypes.cpp
    core/types/QLinkDataTypes.cpp
)

# 设置头文件
set(BACKEND_HEADERS
    services/QLinkBackendService.h
    services/QLinkDataService.h
    communication/QLinkCommunicationFactory.h
    communication/QLinkCommunicationManager.h
    communication/QLinkProtocolsManager.h
    communication/registry/QLinkCommunicationRegistry.h
    communication/interfaces/QLinkCommunicationInterface.h
    communication/interfaces/QLinkProtocolsInterface.h
    data/models/QLinkDataModel.h
    data/models/QLinkTimeSeriesModel.h
    data/pipeline/QLinkDataBatcher.h
    data/pipeline/QLinkDataPipeline.h
    data/processors/QLinkBluetoothProcessor.h
    data/processors/QLinkSerialProcessor.h
    data/storage/QLinkDataStorage.h
    core/utils/QLinkConfigManager.h
    core/utils/QLinkLogger.h
    core/types/QLinkCommunicationTypes.h
    core/types/QLinkDataTypes.h
    core/interfaces/QLinkICommunication.h
    core/interfaces/QLinkIDataProcessor.h
)

# 包含目录
set(BACKEND_INCLUDE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/services
    ${CMAKE_CURRENT_SOURCE_DIR}/communication
    ${CMAKE_CURRENT_SOURCE_DIR}/communication/implementations
    ${CMAKE_CURRENT_SOURCE_DIR}/communication/implementations/serial
    ${CMAKE_CURRENT_SOURCE_DIR}/communication/implementations/tcp
    ${CMAKE_CURRENT_SOURCE_DIR}/communication/implementations/bluetooth
    ${CMAKE_CURRENT_SOURCE_DIR}/communication/interfaces
    ${CMAKE_CURRENT_SOURCE_DIR}/communication/registry
    ${CMAKE_CURRENT_SOURCE_DIR}/data/models
    ${CMAKE_CURRENT_SOURCE_DIR}/data/pipeline
    ${CMAKE_CURRENT_SOURCE_DIR}/data/processors
    ${CMAKE_CURRENT_SOURCE_DIR}/data/storage
    ${CMAKE_CURRENT_SOURCE_DIR}/core/utils
    ${CMAKE_CURRENT_SOURCE_DIR}/core/types
    ${CMAKE_CURRENT_SOURCE_DIR}/core/interfaces
)

include_directories(${BACKEND_INCLUDE_DIRS})


# 创建静态库
add_library(QLinkXToolboxBackend SHARED ${BACKEND_SOURCES} ${BACKEND_HEADERS})

# 创建别名目标
add_library(QLinkXToolbox::Backend ALIAS QLinkXToolboxBackend)

# 链接Qt库和shared库
target_link_libraries(QLinkXToolboxBackend 
    Qt6::Core
    QLinkXToolbox::Shared
)

# 设置包含目录 - 共享给外部使用
target_include_directories(QLinkXToolboxBackend PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/services>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/communication>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/communication/implementations>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/communication/implementations/serial>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/communication/implementations/tcp>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/communication/implementations/bluetooth>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/communication/interfaces>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/communication/registry>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/data/models>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/data/pipeline>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/data/processors>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/data/storage>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/core/utils>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/core/types>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/core/interfaces>
)

# 设置输出属性
set_target_properties(QLinkXToolboxBackend PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/lib
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/lib
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/bin
)

# 安装配置
install(TARGETS QLinkXToolboxBackend
    EXPORT QLinkXToolboxBackendTargets
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
    INCLUDES DESTINATION include
)

# 安装头文件
install(DIRECTORY 
    services/
    communication/
    data/
    core/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)

# 导出目标
install(EXPORT QLinkXToolboxBackendTargets
    FILE QLinkXToolboxBackendTargets.cmake
    NAMESPACE QLinkXToolbox::
    DESTINATION lib/cmake/QLinkXToolbox
)

# 创建导出目标集
export(EXPORT QLinkXToolboxBackendTargets
    FILE ${CMAKE_CURRENT_BINARY_DIR}/QLinkXToolboxBackendTargets.cmake
    NAMESPACE QLinkXToolbox::
)

# # 生成配置文件
# include(CMakePackageConfigHelpers)
# configure_package_config_file(
#     ${CMAKE_CURRENT_SOURCE_DIR}/QLinkXToolboxBackendConfig.cmake.in
#     ${CMAKE_CURRENT_BINARY_DIR}/QLinkXToolboxBackendConfig.cmake
#     INSTALL_DESTINATION lib/cmake/QLinkXToolboxBackend
# )

# # 安装配置文件
# install(FILES
#     ${CMAKE_CURRENT_BINARY_DIR}/QLinkXToolboxBackendConfig.cmake
#     DESTINATION lib/cmake/QLinkXToolboxBackend
# )

# 打印配置信息
message(STATUS "GLinkX Backend Library Configuration:")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Qt Version: ${Qt6_VERSION}")
message(STATUS "  Source Files: ${BACKEND_SOURCES}")
message(STATUS "  Header Files: ${BACKEND_HEADERS}")
message(STATUS "  Output Directory: ${CMAKE_CURRENT_BINARY_DIR}/lib")