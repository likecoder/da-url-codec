cmake_minimum_required(VERSION 3.10)

# 项目名称
project(url_codec)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 生成静态库
add_library(url_codec STATIC
    url_codec.cpp
)

# 设置库的头文件路径
target_include_directories(url_codec
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# 生成测试可执行文件
add_executable(test_url_codec
    test_url_codec.cpp
)

# 链接静态库到测试可执行文件
target_link_libraries(test_url_codec
    PRIVATE
        url_codec
)

# 设置输出目录
set_target_properties(url_codec test_url_codec
    PROPERTIES
        ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/lib
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/lib
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin
)

# 安装目标
install(TARGETS url_codec
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES url_codec.h
    DESTINATION include
)
