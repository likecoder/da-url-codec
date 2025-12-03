#include "url_codec.h"
#include <iostream>
#include <string>
#include <vector>
#include <cassert>

using namespace urlcodec;

void test_basic_encode() {
    std::cout << "测试基本编码功能..." << std::endl;
    
    // 测试RFC3986模式
    std::string input = "Hello World!";
    std::string result = URLCodec::encode(input, EncodeMode::RFC3986);
    assert(result == "Hello%20World%21");
    std::cout << "  RFC3986模式编码: " << input << " -> " << result << std::endl;
    
    // 测试表单模式
    result = URLCodec::encode(input, EncodeMode::FORM_URLENCODE);
    assert(result == "Hello+World%21");
    std::cout << "  表单模式编码: " << input << " -> " << result << std::endl;
    
    std::cout << "  ✓ 基本编码功能测试通过" << std::endl;
}

void test_basic_decode() {
    std::cout << "\n测试基本解码功能..." << std::endl;
    
    // 测试RFC3986模式解码
    std::string input = "Hello%20World%21";
    std::string result = URLCodec::decode(input, false);
    assert(result == "Hello World!");
    std::cout << "  RFC3986模式解码: " << input << " -> " << result << std::endl;
    
    // 测试表单模式解码
    input = "Hello+World%21";
    result = URLCodec::decode(input, true);
    assert(result == "Hello World!");
    std::cout << "  表单模式解码: " << input << " -> " << result << std::endl;
    
    std::cout << "  ✓ 基本解码功能测试通过" << std::endl;
}

void test_utf8_support() {
    std::cout << "\n测试UTF-8支持..." << std::endl;
    
    // 测试中文字符
    std::string input = "你好，世界！";
    std::string encoded = URLCodec::encode(input);
    std::string decoded = URLCodec::decode(encoded);
    
    std::cout << "  原始: " << input << std::endl;
    std::cout << "  编码: " << encoded << std::endl;
    std::cout << "  解码: " << decoded << std::endl;
    
    assert(decoded == input);
    std::cout << "  ✓ UTF-8支持测试通过" << std::endl;
}

void test_special_chars() {
    std::cout << "\n测试特殊字符处理..." << std::endl;
    
    std::string input = "!@#$%^&*()_+-=[]{}|;':\"<>,.?/~`";
    std::string encoded = URLCodec::encode(input);
    std::string decoded = URLCodec::decode(encoded);
    
    std::cout << "  原始: " << input << std::endl;
    std::cout << "  编码: " << encoded << std::endl;
    std::cout << "  解码: " << decoded << std::endl;
    
    assert(decoded == input);
    std::cout << "  ✓ 特殊字符处理测试通过" << std::endl;
}

void test_error_handling() {
    std::cout << "\n测试错误处理..." << std::endl;
    
    // 测试不完整的百分号编码
    try {
        URLCodec::decode("test%");
        assert(false); // 应该抛出异常
    } catch (const DecodeError& e) {
        std::cout << "  ✓ 正确捕获不完整百分号编码错误: " << e.what() << std::endl;
    }
    
    // 测试无效的十六进制字符
    try {
        URLCodec::decode("test%XX");
        assert(false); // 应该抛出异常
    } catch (const DecodeError& e) {
        std::cout << "  ✓ 正确捕获无效十六进制字符错误: " << e.what() << std::endl;
    }
    
    // 测试只有一个十六进制字符
    try {
        URLCodec::decode("test%1");
        assert(false); // 应该抛出异常
    } catch (const DecodeError& e) {
        std::cout << "  ✓ 正确捕获单个十六进制字符错误: " << e.what() << std::endl;
    }
    
    std::cout << "  ✓ 错误处理测试通过" << std::endl;
}

void test_edge_cases() {
    std::cout << "\n测试边界情况..." << std::endl;
    
    // 空字符串
    assert(URLCodec::encode("") == "");
    assert(URLCodec::decode("") == "");
    std::cout << "  ✓ 空字符串测试通过" << std::endl;
    
    // 全是空格的字符串
    std::string spaces = "   ";
    assert(URLCodec::encode(spaces, EncodeMode::RFC3986) == "%20%20%20");
    assert(URLCodec::encode(spaces, EncodeMode::FORM_URLENCODE) == "+++");
    std::cout << "  ✓ 全空格字符串测试通过" << std::endl;
    
    // 全是需要编码的字符
    std::string all_special = "\x00\x7F\xFF";
    std::string encoded = URLCodec::encode(all_special);
    std::string decoded = URLCodec::decode(encoded);
    assert(decoded == all_special);
    std::cout << "  ✓ 全特殊字符测试通过" << std::endl;
    
    std::cout << "  ✓ 边界情况测试通过" << std::endl;
}

int main() {
    std::cout << "=== URL编解码库测试程序 ===" << std::endl;
    
    try {
        test_basic_encode();
        test_basic_decode();
        test_utf8_support();
        test_special_chars();
        test_error_handling();
        test_edge_cases();
        
        std::cout << "\n=== 所有测试通过！ ===" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n=== 测试失败: " << e.what() << " ===" << std::endl;
        return 1;
    }
}