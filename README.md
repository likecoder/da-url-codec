# URL编解码库

一个符合RFC3986标准的高性能URL编解码库，采用C++语言开发，支持UTF-8字符集和HTML表单兼容模式。

## 功能特性

### 1. 符合RFC3986标准
- 严格遵循RFC3986标准的URL编码规则
- 正确处理未保留字符集：A-Z, a-z, 0-9, -, ., _, ~

### 2. 高性能查找表技术
- 采用预计算的布尔数组查找表，O(1)时间复杂度判断字符是否需要编码
- 相比传统的条件判断方式，性能提升显著

### 3. 双模式空格处理
- **RFC3986模式**：将空格编码为%20（默认）
- **FormData模式**：将空格编码为+，兼容HTML表单提交格式

### 4. 完整的UTF-8支持
- 将输入字符串视为原始字节流处理
- 正确处理中文、日文、韩文等多字节字符
- 不会因字符宽度误判导致数据损坏

### 5. 鲁棒的错误检测机制
- 检测百分号位于字符串末尾的错误
- 检测百分号后跟随非法十六进制字符的错误
- 抛出具体的异常信息，包含错误类型和位置

### 6. 十六进制大小写不敏感
- 解码时支持大小写混合的十六进制字符

## 快速开始

### 构建项目

1. 创建构建目录：
```bash
mkdir build
cd build
```

2. 运行CMake：
```bash
cmake ..
```

3. 编译项目：
```bash
make
```

4. 运行测试：
```bash
./bin/test_url_codec
```

### 使用示例

```cpp
#include "url_codec.h"
#include <iostream>
#include <string>

using namespace url;

int main() {
    // 基本编码示例
    std::string input = "Hello World! 中文测试";
    std::string encoded = encode(input);
    std::string decoded = decode(encoded);

    std::cout << "原始字符串: " << input << std::endl;
    std::cout << "RFC3986编码: " << encoded << std::endl;
    std::cout << "解码字符串: " << decoded << std::endl;

    // 表单模式编码示例
    std::string form_encoded = encode(input, EncodeMode::FormData);
    std::string form_decoded = decode(form_encoded, EncodeMode::FormData);

    std::cout << "表单模式编码: " << form_encoded << std::endl;
    std::cout << "表单模式解码: " << form_decoded << std::endl;

    return 0;
}
```

## API参考

### 枚举类型

#### EncodeMode
编码模式枚举：
- `RFC3986`：严格遵循RFC3986标准，空格编码为%20
- `FormData`：兼容HTML表单，空格编码为+

#### DecodeErrorType
解码错误类型枚举：
- `INVALID_PERCENT`：百分号位于字符串末尾
- `INVALID_HEX_CHAR`：百分号后跟随非法十六进制字符
- `UNKNOWN_ERROR`：未知错误

### 异常类

#### DecodeException
解码异常类，继承自`std::runtime_error`：
- `DecodeException(DecodeErrorType error_type, size_t position)`：构造函数
- `DecodeErrorType get_error_type() const`：获取错误类型
- `size_t get_position() const`：获取错误发生的位置

### 函数

#### encode
```cpp
std::string encode(const std::string& input, EncodeMode mode = EncodeMode::RFC3986);
```
URL编码函数：
- `input`：输入字符串（UTF-8编码）
- `mode`：编码模式，默认RFC3986
- 返回：编码后的字符串

#### decode
```cpp
std::string decode(const std::string& input, EncodeMode mode = EncodeMode::RFC3986);
```
URL解码函数：
- `input`：输入字符串
- `mode`：解码模式，默认RFC3986
- 返回：解码后的字符串（UTF-8编码）
- 抛出：`DecodeException`当输入格式错误时

## 性能优化

### 查找表技术
使用预计算的布尔数组`is_unreserved[256]`，可以在O(1)时间内判断字符是否属于未保留字符集，避免了复杂的条件判断。

### 空间预分配
在编码和解码函数中，提前预分配足够的空间，减少内存分配次数，提高性能。

## 测试覆盖

测试套件包含以下测试用例：
- 基本编码解码测试
- 表单模式测试
- UTF-8支持测试
- 错误处理测试
- 十六进制大小写不敏感测试

## 许可证

MIT License