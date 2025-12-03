# URL编解码库

一个符合RFC3986标准的C++ URL编解码库，采用查找表技术优化处理速度，支持UTF-8字符集和表单提交格式。

## 特性

1. **高效编码引擎**：基于预先计算的查找表快速判断字符是否属于未保留字符集
2. **双模式切换**：支持RFC3986标准模式和HTML表单兼容模式
3. **UTF-8支持**：正确处理中文等多字节字符
4. **鲁棒的错误检测**：在解码过程中检测畸形输入并抛出异常
5. **大小写不敏感**：支持十六进制数字的大小写解析

## 快速开始

### 构建库

```bash
mkdir build
cd build
cmake ..
make
```

### 运行测试

```bash
./test_url_codec
```

## API参考

### 命名空间

```cpp
namespace urlcodec
```

### 编码模式枚举

```cpp
enum class EncodeMode {
    RFC3986,      // 严格遵循RFC3986标准，空格编码为%20
    FORM_URLENCODE // 兼容HTML表单，空格编码为+
};
```

### 解码异常类

```cpp
class DecodeError : public std::runtime_error {
public:
    // 获取错误发生的位置
    size_t position() const;
};
```

### URLCodec类

#### 编码方法

```cpp
static std::string encode(const std::string& input, EncodeMode mode = EncodeMode::RFC3986);
```

**参数**：
- `input`: 要编码的输入字符串
- `mode`: 编码模式，默认为RFC3986标准模式

**返回**：
- 编码后的字符串

#### 解码方法

```cpp
static std::string decode(const std::string& input, bool form_mode = false);
```

**参数**：
- `input`: 要解码的输入字符串
- `form_mode`: 是否启用表单模式（将+还原为空格），默认为false

**返回**：
- 解码后的字符串

**异常**：
- `DecodeError`: 当输入格式错误时抛出

## 使用示例

### 基本编码

```cpp
#include "url_codec.h"
#include <iostream>

using namespace urlcodec;

int main() {
    std::string input = "Hello World!";
    
    // RFC3986标准模式编码
    std::string encoded_rfc = URLCodec::encode(input, EncodeMode::RFC3986);
    std::cout << "RFC3986编码: " << encoded_rfc << std::endl; // 输出: Hello%20World%21
    
    // 表单模式编码
    std::string encoded_form = URLCodec::encode(input, EncodeMode::FORM_URLENCODE);
    std::cout << "表单模式编码: " << encoded_form << std::endl; // 输出: Hello+World%21
    
    return 0;
}
```

### 基本解码

```cpp
#include "url_codec.h"
#include <iostream>

using namespace urlcodec;

int main() {
    // RFC3986标准模式解码
    std::string input_rfc = "Hello%20World%21";
    std::string decoded_rfc = URLCodec::decode(input_rfc, false);
    std::cout << "RFC3986解码: " << decoded_rfc << std::endl; // 输出: Hello World!
    
    // 表单模式解码
    std::string input_form = "Hello+World%21";
    std::string decoded_form = URLCodec::decode(input_form, true);
    std::cout << "表单模式解码: " << decoded_form << std::endl; // 输出: Hello World!
    
    return 0;
}
```

### UTF-8支持

```cpp
#include "url_codec.h"
#include <iostream>

using namespace urlcodec;

int main() {
    std::string input = "你好，世界！";
    std::string encoded = URLCodec::encode(input);
    std::string decoded = URLCodec::decode(encoded);
    
    std::cout << "原始: " << input << std::endl;
    std::cout << "编码: " << encoded << std::endl;
    std::cout << "解码: " << decoded << std::endl;
    
    return 0;
}
```

### 错误处理

```cpp
#include "url_codec.h"
#include <iostream>

using namespace urlcodec;

int main() {
    try {
        // 测试无效的十六进制字符
        std::string result = URLCodec::decode("test%XX");
    } catch (const DecodeError& e) {
        std::cerr << "解码错误: " << e.what() << std::endl;
        std::cerr << "错误位置: " << e.position() << std::endl;
    }
    
    return 0;
}
```

## RFC3986标准

本库严格遵循RFC3986标准，定义的未保留字符包括：
- 字母：A-Z, a-z
- 数字：0-9
- 特殊字符：- . _ ~

其他字符都将被编码为百分号后跟两位十六进制数的形式。

## 性能优化

1. **查找表技术**：预先计算256个字符的未保留状态，O(1)时间判断
2. **批量处理**：使用ostringstream提高字符串拼接效率
3. **最小化内存分配**：预先估计输出字符串大小，减少内存分配次数

## 许可证

MIT License