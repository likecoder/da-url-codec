#ifndef URL_CODEC_H
#define URL_CODEC_H

#include <string>
#include <stdexcept>

class URLCodec {
public:
    enum class SpaceMode {
        RFC3986,  // 空格编码为 %20
        Form      // 空格编码为 +
    };

    // 编码URL字符串
    static std::string encode(const std::string& input, SpaceMode space_mode = SpaceMode::RFC3986);

    // 解码URL字符串
    static std::string decode(const std::string& input, SpaceMode space_mode = SpaceMode::RFC3986);

    // 异常类
    class DecodeError : public std::runtime_error {
    public:
        explicit DecodeError(const std::string& message) : std::runtime_error(message) {}
    };

private:
    // 初始化未保留字符查找表
    static void initialize_lookup_table();

    // 检查字符是否为未保留字符
    static bool is_unreserved_char(unsigned char c);

    // 十六进制字符到值的转换
    static int hex_to_int(unsigned char c);

    // 未保留字符查找表
    static bool unreserved_chars[256];
    static bool initialized;
};

#endif // URL_CODEC_H