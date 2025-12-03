cmake_minimum_required(VERSION 3.10)
project(url_codec)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 创建URL编解码库
add_library(url_codec STATIC
    url_codec.cpp
)

# 包含头文件目录
target_include_directories(url_codec PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 创建测试程序
add_executable(test_url_codec
    test_url_codec.cpp
)

# 链接URL编解码库
target_link_libraries(test_url_codec
    url_codec
)

# 安装库和头文件
install(TARGETS url_codec
    ARCHIVE DESTINATION lib
)
install(FILES url_codec.h
    DESTINATION include
)
