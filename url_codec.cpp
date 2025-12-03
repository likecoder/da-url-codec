#include "url_codec.h"
#include <cctype>
#include <algorithm>

namespace url {

// 预计算的查找表，用于快速判断字符是否为未保留字符
// RFC3986标准：未保留字符包括A-Z, a-z, 0-9, -, ., _, ~
static const bool is_unreserved[256] = {
    // 0x00 - 0x1F
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    // 0x20 - 0x2F
    false, true,  false, false, false, false, false, true,  // ' ' ! " # $ % & ' ( ) * + , - . /
    // 0x30 - 0x3F
    true,  true,  true,  true,  true,  true,  true,  true,  // 0-9 : ; < = > ?
    true,  true,  true,  true,  true,  true,  true,  true,
    // 0x40 - 0x4F
    false, true,  true,  true,  true,  true,  true,  true,  // @ A-Z
    true,  true,  true,  true,  true,  true,  true,  true,
    true,  true,  true,  true,  true,  true,  true,  true,
    true,  true,  true,  true,  true,  true,  true,  true,
    // 0x50 - 0x5F
    true,  true,  true,  true,  true,  true,  true,  true,  // P-Z [ \ ] ^ _
    // 0x60 - 0x6F
    false, true,  true,  true,  true,  true,  true,  true,  // ` a-z
    true,  true,  true,  true,  true,  true,  true,  true,
    true,  true,  true,  true,  true,  true,  true,  true,
    true,  true,  true,  true,  true,  true,  true,  true,
    // 0x70 - 0x7F
    true,  true,  true,  true,  true,  true,  true,  true,  // p-z { | } ~ DEL
    // 0x80 - 0xFF
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false,
    false, false, false, false, false, false, false, false
};

// 十六进制字符表
static const char hex_chars[] = "0123456789ABCDEF";

// 将十六进制字符转换为数值
static inline int hex_to_int(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1; // 非法字符
}

DecodeException::DecodeException(DecodeErrorType error_type, size_t position)
    : std::runtime_error("URL decode error"), error_type_(error_type), position_(position) {}

DecodeErrorType DecodeException::get_error_type() const {
    return error_type_;
}

size_t DecodeException::get_position() const {
    return position_;
}

std::string encode(const std::string& input, EncodeMode mode) {
    std::string output;
    output.reserve(input.size() * 3); // 预分配空间，最坏情况每个字符需要3个字节

    for (unsigned char c : input) {
        if (is_unreserved[c]) {
            output += c;
        } else if (c == ' ' && mode == EncodeMode::FormData) {
            output += '+';
        } else {
            // 编码为%XX格式
            output += '%';
            output += hex_chars[(c >> 4) & 0xF];
            output += hex_chars[c & 0xF];
        }
    }

    return output;
}

std::string decode(const std::string& input, EncodeMode mode) {
    std::string output;
    output.reserve(input.size()); // 预分配空间

    for (size_t i = 0; i < input.size(); ++i) {
        char c = input[i];

        if (c == '+' && mode == EncodeMode::FormData) {
            output += ' ';
        } else if (c == '%') {
            // 检查是否有足够的字符
            if (i + 2 >= input.size()) {
                throw DecodeException(DecodeErrorType::INVALID_PERCENT, i);
            }

            // 解析两个十六进制字符
            int high = hex_to_int(input[i + 1]);
            int low = hex_to_int(input[i + 2]);

            if (high == -1 || low == -1) {
                throw DecodeException(DecodeErrorType::INVALID_HEX_CHAR, i + 1);
            }

            output += static_cast<char>((high << 4) | low);
            i += 2; // 跳过已处理的两个字符
        } else {
            output += c;
        }
    }

    return output;
}

} // namespace url
