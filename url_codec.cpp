#include "url_codec.h"
#include <algorithm>

// 静态成员初始化
bool URLCodec::unreserved_chars[256] = {false};
bool URLCodec::initialized = false;

void URLCodec::initialize_lookup_table() {
    if (initialized) return;

    // RFC3986未保留字符：A-Z, a-z, 0-9, -, ., _, ~
    for (int i = 'A'; i <= 'Z'; ++i) {
        unreserved_chars[i] = true;
    }
    for (int i = 'a'; i <= 'z'; ++i) {
        unreserved_chars[i] = true;
    }
    for (int i = '0'; i <= '9'; ++i) {
        unreserved_chars[i] = true;
    }
    unreserved_chars['-'] = true;
    unreserved_chars['.'] = true;
    unreserved_chars['_'] = true;
    unreserved_chars['~'] = true;

    initialized = true;
}

bool URLCodec::is_unreserved_char(unsigned char c) {
    initialize_lookup_table();
    return unreserved_chars[c];
}

int URLCodec::hex_to_int(unsigned char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    } else if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;  // 无效的十六进制字符
}

std::string URLCodec::encode(const std::string& input, SpaceMode space_mode) {
    std::string result;
    result.reserve(input.size() * 3);  // 预分配足够的空间

    for (unsigned char c : input) {
        if (c == ' ') {
            if (space_mode == SpaceMode::Form) {
                result += '+';
            } else {
                result += "%20";
            }
        } else if (is_unreserved_char(c)) {
            result += c;
        } else {
            // 编码为 %XX 形式
            result += '%';
            static const char hex_chars[] = "0123456789ABCDEF";
            result += hex_chars[(c >> 4) & 0xF];
            result += hex_chars[c & 0xF];
        }
    }

    return result;
}

std::string URLCodec::decode(const std::string& input, SpaceMode space_mode) {
    std::string result;
    result.reserve(input.size());  // 预分配足够的空间

    for (size_t i = 0; i < input.size(); ++i) {
        if (input[i] == '+') {
            if (space_mode == SpaceMode::Form) {
                result += ' ';
            } else {
                result += '+';
            }
        } else if (input[i] == '%') {
            // 检查是否有足够的字符
            if (i + 2 >= input.size()) {
                throw DecodeError("Invalid URL encoding: % at end of string");
            }

            // 解析十六进制值
            int high = hex_to_int(static_cast<unsigned char>(input[i + 1]));
            int low = hex_to_int(static_cast<unsigned char>(input[i + 2]));

            if (high == -1 || low == -1) {
                throw DecodeError("Invalid URL encoding: non-hex character after %");
            }

            result += static_cast<char>((high << 4) | low);
            i += 2;  // 跳过已处理的两个十六进制字符
        } else {
            result += input[i];
        }
    }

    return result;
}
