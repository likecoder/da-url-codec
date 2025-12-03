cmake_minimum_required(VERSION 3.10)
project(url_codec)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 生成静态库
add_library(url_codec STATIC url_codec.cpp)

# 设置库的头文件目录
target_include_directories(url_codec PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# 生成测试程序
add_executable(test_url_codec test_url_codec.cpp)

# 链接测试程序到库
target_link_libraries(test_url_codec url_codec)

# 安装目标
install(TARGETS url_codec DESTINATION lib)
install(FILES url_codec.h DESTINATION include)