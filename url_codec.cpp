#include "url_codec.h"
#include <cctype>
#include <iomanip>
#include <sstream>

namespace urlcodec {

// 初始化查找表
bool URLCodec::is_unreserved_[256] = {};

void URLCodec::initialize_lookup_table() {
    // RFC3986定义的未保留字符：字母、数字、连字符、点号、下划线、波浪线
    for (int i = 0; i < 256; ++i) {
        is_unreserved_[i] = 
            (i >= 'a' && i <= 'z') ||
            (i >= 'A' && i <= 'Z') ||
            (i >= '0' && i <= '9') ||
            i == '-' || i == '.' || i == '_' || i == '~';
    }
}

// 静态初始化查找表
struct LookupTableInitializer {
    LookupTableInitializer() {
        URLCodec::initialize_lookup_table();
    }
};

static LookupTableInitializer initializer;

bool URLCodec::is_unreserved(unsigned char c) {
    return is_unreserved_[c];
}

std::string URLCodec::byte_to_hex(unsigned char byte) {
    std::ostringstream oss;
    oss << '%' << std::uppercase << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(byte);
    return oss.str();
}

std::string URLCodec::encode(const std::string& input, EncodeMode mode) {
    std::ostringstream result;
    
    for (unsigned char c : input) {
        if (is_unreserved(c)) {
            // 未保留字符直接输出
            result << c;
        } else if (c == ' ') {
            // 空格处理
            if (mode == EncodeMode::FORM_URLENCODE) {
                result << '+';
            } else {
                result << "%20";
            }
        } else {
            // 其他字符进行百分号编码
            result << byte_to_hex(c);
        }
    }
    
    return result.str();
}

int URLCodec::hex_to_int(char c, size_t position) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'A' && c <= 'F') {
        return 10 + (c - 'A');
    } else if (c >= 'a' && c <= 'f') {
        return 10 + (c - 'a');
    } else {
        throw DecodeError("Invalid hex character '" + std::string(1, c) + "'", position);
    }
}

std::string URLCodec::decode(const std::string& input, bool form_mode) {
    std::string result;
    size_t length = input.size();
    size_t i = 0;
    
    while (i < length) {
        if (input[i] == '%') {
            // 处理百分号编码
            if (i + 2 >= length) {
                throw DecodeError("Incomplete percent encoding", i);
            }
            
            int high = hex_to_int(input[i + 1], i + 1);
            int low = hex_to_int(input[i + 2], i + 2);
            unsigned char byte = static_cast<unsigned char>((high << 4) | low);
            
            result += byte;
            i += 3;
        } else if (form_mode && input[i] == '+') {
            // 表单模式下将+转换为空格
            result += ' ';
            i += 1;
        } else {
            // 普通字符直接复制
            result += input[i];
            i += 1;
        }
    }
    
    return result;
}

} // namespace urlcodec