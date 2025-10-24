cmake_minimum_required(VERSION 3.10)
project(TemplateMetaprogramming VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 编译选项
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# 包含目录
include_directories(include)

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 源文件
file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE HEADERS "include/*.h")

# 主程序
if(EXISTS "${CMAKE_SOURCE_DIR}/src/main.cpp")
    add_executable(template_demo ${SOURCES} ${HEADERS})
endif()

# 测试程序
file(GLOB TEST_SOURCES "tests/*.cpp")
foreach(test_source ${TEST_SOURCES})
    get_filename_component(test_name ${test_source} NAME_WE)
    add_executable(${test_name} ${test_source})
    target_include_directories(${test_name} PRIVATE include)
endforeach()

# 基础示例
file(GLOB BASIC_EXAMPLE_SOURCES "examples/basic_examples/*.cpp")
foreach(example_source ${BASIC_EXAMPLE_SOURCES})
    get_filename_component(example_name ${example_source} NAME_WE)
    add_executable(${example_name} ${example_source})
    target_include_directories(${example_name} PRIVATE include)
endforeach()

# 高级示例
file(GLOB ADVANCED_EXAMPLE_SOURCES "examples/advanced_examples/*.cpp")
foreach(example_source ${ADVANCED_EXAMPLE_SOURCES})
    get_filename_component(example_name ${example_source} NAME_WE)
    add_executable(${example_name} ${example_source})
    target_include_directories(${example_name} PRIVATE include)
endforeach()

# 性能测试
file(GLOB PERFORMANCE_TEST_SOURCES "examples/performance_tests/*.cpp")
foreach(test_source ${PERFORMANCE_TEST_SOURCES})
    get_filename_component(test_name ${test_source} NAME_WE)
    add_executable(${test_name} ${test_source})
    target_include_directories(${test_name} PRIVATE include)
endforeach()

# 自定义目标
add_custom_target(run_tests
    COMMENT "运行所有测试"
)

# 为每个测试添加运行命令
foreach(test_source ${TEST_SOURCES})
    get_filename_component(test_name ${test_source} NAME_WE)
    add_custom_command(TARGET run_tests POST_BUILD
        COMMAND ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${test_name}
        COMMENT "运行 ${test_name}"
        VERBATIM
    )
endforeach()

# 安装规则
install(TARGETS 
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

install(DIRECTORY include/ DESTINATION include)

# 打包配置
set(CPACK_PACKAGE_NAME "TemplateMetaprogramming")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "C++ Template Metaprogramming Examples")
set(CPACK_PACKAGE_VENDOR "Template Learning Project")

include(CPack)

# 显示配置信息
message(STATUS "项目名称: ${PROJECT_NAME}")
message(STATUS "项目版本: ${PROJECT_VERSION}")
message(STATUS "C++标准: ${CMAKE_CXX_STANDARD}")
message(STATUS "编译器: ${CMAKE_CXX_COMPILER}")
message(STATUS "构建类型: ${CMAKE_BUILD_TYPE}")
message(STATUS "输出目录: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")

# 可选：启用测试框架
option(ENABLE_TESTING "启用测试" ON)
if(ENABLE_TESTING)
    enable_testing()
    
    # 为每个测试添加CTest
    foreach(test_source ${TEST_SOURCES})
        get_filename_component(test_name ${test_source} NAME_WE)
        add_test(NAME ${test_name} COMMAND ${test_name})
    endforeach()
endif()

# 可选：代码覆盖率
option(ENABLE_COVERAGE "启用代码覆盖率" OFF)
if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --coverage")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")
endif()

# 可选：静态分析
option(ENABLE_CLANG_TIDY "启用clang-tidy" OFF)
if(ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE NAMES "clang-tidy")
    if(CLANG_TIDY_EXE)
        set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
        message(STATUS "启用clang-tidy: ${CLANG_TIDY_EXE}")
    else()
        message(WARNING "未找到clang-tidy")
    endif()
endif()