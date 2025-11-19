
cmake_minimum_required(VERSION 3.16)
project(GLinkXFrontendTests VERSION 1.0.0 LANGUAGES CXX)

# # 设置C++标准
# set(CMAKE_CXX_STANDARD 17)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)
# set(CMAKE_AUTOMOC ON)

# # 查找Qt6组件
# find_package(Qt6 REQUIRED COMPONENTS Core Test)



# # 共享模块测试配置
# set(TEST_SOURCES
#     TestQLinkConfig.cpp
# )

# # 创建测试可执行文件
# add_executable(GLinkXFrontendTests ${TEST_SOURCES})

# # 链接依赖库
# target_link_libraries(GLinkXFrontendTests
#     PRIVATE
#     QLinkXToolbox::Frontend
#     Qt6::Core
#     Qt6::Test
# )

# # 设置包含目录
# target_include_directories(GLinkXFrontendTests
#     PRIVATE
#     ${CMAKE_CURRENT_SOURCE_DIR}/../../shared
#     ${CMAKE_CURRENT_SOURCE_DIR}/../../shared/config
#     ${CMAKE_CURRENT_SOURCE_DIR}/../../shared/types
# )

# # 添加测试
# add_test(NAME GLinkXFrontendTests COMMAND GLinkXFrontendTests)
