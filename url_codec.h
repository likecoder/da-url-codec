#ifndef URL_CODEC_H
#define URL_CODEC_H

#include <string>
#include <stdexcept>

namespace urlcodec {

// 编码模式枚举
enum class EncodeMode {
    RFC3986,      // 严格遵循RFC3986标准，空格编码为%20
    FORM_URLENCODE // 兼容HTML表单，空格编码为+
};

// 解码异常类
class DecodeError : public std::runtime_error {
public:
    DecodeError(const std::string& message, size_t position = std::string::npos)
        : std::runtime_error(message + (position != std::string::npos ? " at position " + std::to_string(position) : "")),
          position_(position) {}
    
    size_t position() const { return position_; }
    
private:
    size_t position_;
};

// URL编解码类
class URLCodec {
public:
    // 编码字符串
    // 参数:
    //   input: 输入字符串
    //   mode: 编码模式
    // 返回:
    //   编码后的字符串
    static std::string encode(const std::string& input, EncodeMode mode = EncodeMode::RFC3986);
    
    // 解码字符串
    // 参数:
    //   input: 输入字符串
    //   form_mode: 是否启用表单模式（将+还原为空格）
    // 返回:
    //   解码后的字符串
    // 异常:
    //   DecodeError: 当输入格式错误时抛出
    static std::string decode(const std::string& input, bool form_mode = false);
    
    // 初始化查找表（供静态初始化使用）
    static void initialize_lookup_table();
    
private:
    // 预计算的查找表，用于快速判断字符是否为未保留字符
    static bool is_unreserved_[256];
    
    // 检查字符是否为未保留字符
    static bool is_unreserved(unsigned char c);
    
    // 将十六进制字符转换为整数
    static int hex_to_int(char c, size_t position);
    
    // 将字节转换为两位十六进制字符串
    static std::string byte_to_hex(unsigned char byte);
};

} // namespace urlcodec

#endif // URL_CODEC_H