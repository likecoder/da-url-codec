# 编译器设置
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic

# 目标文件
TARGET_LIB = liburl_codec.a
TARGET_TEST = test_url_codec

# 源文件
LIB_SOURCES = url_codec.cpp
TEST_SOURCES = test_url_codec.cpp

# 目标目录
LIB_DIR = lib
BIN_DIR = bin

# 目标文件路径
LIB_TARGET = $(LIB_DIR)/$(TARGET_LIB)
TEST_TARGET = $(BIN_DIR)/$(TARGET_TEST)

# 目标依赖
all: $(LIB_TARGET) $(TEST_TARGET)

# 生成静态库
$(LIB_TARGET): $(LIB_SOURCES)
	mkdir -p $(LIB_DIR)
	$(CXX) $(CXXFLAGS) -c $(LIB_SOURCES) -o url_codec.o
	ar rcs $(LIB_TARGET) url_codec.o
	rm -f url_codec.o

# 生成测试可执行文件
$(TEST_TARGET): $(TEST_SOURCES) $(LIB_TARGET)
	mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(TEST_SOURCES) -L$(LIB_DIR) -lurl_codec -o $(TEST_TARGET)

# 运行测试
test:
	$(TEST_TARGET)

# 清理目标
clean:
	rm -rf $(LIB_DIR) $(BIN_DIR) *.o

.PHONY: all test clean
