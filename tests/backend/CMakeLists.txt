# GLinkX Toolbox Backend Tests
# CMake configuration for backend services unit tests

cmake_minimum_required(VERSION 3.16)
project(GLinkXBackendTests VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 查找Qt6组件
find_package(Qt6 REQUIRED COMPONENTS Core Test)

# 直接链接到backend和shared库

# 设置源文件
set(BACKEND_TEST_SOURCES
    TestMain.cpp
    TestQLinkBackendService.cpp
    TestQLinkDataService.cpp
)

# 设置头文件
set(BACKEND_TEST_HEADERS
    TestQLinkBackendService.h
    TestQLinkDataService.h
)

# 创建测试可执行文件
add_executable(GLinkXBackendTests ${BACKEND_TEST_SOURCES} ${BACKEND_TEST_HEADERS})

# 链接Qt库和项目库
target_link_libraries(GLinkXBackendTests PUBLIC
    Qt6::Core
    Qt6::Test
    QLinkXToolbox::Backend
    QLinkXToolbox::Shared
)

# 设置包含目录
target_include_directories(GLinkXBackendTests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)


# 设置输出属性
set_target_properties(GLinkXBackendTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/bin
)

# 添加测试
add_test(NAME BackendServiceTests COMMAND GLinkXBackendTests)

# 设置测试属性
set_tests_properties(BackendServiceTests PROPERTIES
    TIMEOUT 300
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/bin
)

# 添加自定义目标用于运行测试
add_custom_target(run-backend-tests
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/bin/GLinkXBackendTests
    DEPENDS GLinkXBackendTests
    COMMENT "Running backend services tests"
)

# 添加自定义目标用于生成测试报告
add_custom_target(backend-test-report
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/bin/GLinkXBackendTests -o backend_test_report.xml,xunitxml
    DEPENDS GLinkXBackendTests
    COMMENT "Generating backend test report"
)

# 调试模式设置
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(GLinkXBackendTests PRIVATE DEBUG)
    target_compile_options(GLinkXBackendTests PRIVATE -g -O0)
else()
    target_compile_options(GLinkXBackendTests PRIVATE -O2)
endif()

# 添加代码覆盖率支持（如果可用）
if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(GLinkXBackendTests PRIVATE --coverage)
    target_link_libraries(GLinkXBackendTests --coverage)
endif()

# 打印配置信息
message(STATUS "GLinkX Backend Tests Configuration:")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Qt Version: ${Qt6_VERSION}")
message(STATUS "  Source Files: ${BACKEND_TEST_SOURCES}")
message(STATUS "  Output Directory: ${CMAKE_CURRENT_BINARY_DIR}/bin")