#include "url_codec.h"
#include <iostream>
#include <string>
#include <cassert>

using namespace url;

void test_basic_encode_decode() {
    std::cout << "Testing basic encode/decode..." << std::endl;

    // 测试基本字符
    std::string test1 = "Hello World!";
    std::string encoded1 = encode(test1);
    std::string decoded1 = decode(encoded1);
    assert(encoded1 == "Hello%20World!");
    assert(decoded1 == test1);
    std::cout << "  ✓ Basic characters: " << test1 << " -> " << encoded1 << " -> " << decoded1 << std::endl;

    // 测试特殊字符
    std::string test2 = "!@#$%^&*()_+-=[]{}|;:,.<>?";
    std::string encoded2 = encode(test2);
    std::string decoded2 = decode(encoded2);
    assert(decoded2 == test2);
    std::cout << "  ✓ Special characters: passed" << std::endl;

    // 测试数字
    std::string test3 = "1234567890";
    std::string encoded3 = encode(test3);
    std::string decoded3 = decode(encoded3);
    assert(encoded3 == test3);
    assert(decoded3 == test3);
    std::cout << "  ✓ Numbers: passed" << std::endl;

    std::cout << "✓ Basic encode/decode tests passed!" << std::endl;
}

void test_form_mode() {
    std::cout << "Testing form mode..." << std::endl;

    // 测试表单模式下的空格处理
    std::string test1 = "Hello World!";
    std::string encoded1 = encode(test1, EncodeMode::FormData);
    std::string decoded1 = decode(encoded1, EncodeMode::FormData);
    assert(encoded1 == "Hello+World!");
    assert(decoded1 == test1);
    std::cout << "  ✓ Form mode space handling: " << test1 << " -> " << encoded1 << " -> " << decoded1 << std::endl;

    // 测试混合模式
    std::string test2 = "Hello World! 中文测试";
    std::string encoded2 = encode(test2, EncodeMode::FormData);
    std::string decoded2 = decode(encoded2, EncodeMode::FormData);
    assert(decoded2 == test2);
    std::cout << "  ✓ Form mode mixed content: passed" << std::endl;

    std::cout << "✓ Form mode tests passed!" << std::endl;
}

void test_utf8_support() {
    std::cout << "Testing UTF-8 support..." << std::endl;

    // 测试中文
    std::string test1 = "中文测试";
    std::string encoded1 = encode(test1);
    std::string decoded1 = decode(encoded1);
    assert(decoded1 == test1);
    std::cout << "  ✓ Chinese characters: " << test1 << " -> " << encoded1 << " -> " << decoded1 << std::endl;

    // 测试日文
    std::string test2 = "日本語テスト";
    std::string encoded2 = encode(test2);
    std::string decoded2 = decode(encoded2);
    assert(decoded2 == test2);
    std::cout << "  ✓ Japanese characters: " << test2 << " -> " << encoded2 << " -> " << decoded2 << std::endl;

    // 测试韩文
    std::string test3 = "한글테스트";
    std::string encoded3 = encode(test3);
    std::string decoded3 = decode(encoded3);
    assert(decoded3 == test3);
    std::cout << "  ✓ Korean characters: " << test3 << " -> " << encoded3 << " -> " << decoded3 << std::endl;

    // 测试特殊符号
    std::string test4 = "€£¥©®";
    std::string encoded4 = encode(test4);
    std::string decoded4 = decode(encoded4);
    assert(decoded4 == test4);
    std::cout << "  ✓ Special symbols: " << test4 << " -> " << encoded4 << " -> " << decoded4 << std::endl;

    std::cout << "✓ UTF-8 support tests passed!" << std::endl;
}

void test_error_handling() {
    std::cout << "Testing error handling..." << std::endl;

    // 测试百分号位于末尾
    try {
        decode("Hello%");
        assert(false); // 应该抛出异常
    } catch (const DecodeException& e) {
        assert(e.get_error_type() == DecodeErrorType::INVALID_PERCENT);
        assert(e.get_position() == 5);
        std::cout << "  ✓ Invalid percent at end: caught expected exception" << std::endl;
    }

    // 测试百分号后只有一个字符
    try {
        decode("Hello%a");
        assert(false); // 应该抛出异常
    } catch (const DecodeException& e) {
        assert(e.get_error_type() == DecodeErrorType::INVALID_PERCENT);
        assert(e.get_position() == 5);
        std::cout << "  ✓ Invalid percent with one char: caught expected exception" << std::endl;
    }

    // 测试百分号后跟随非法字符
    try {
        decode("Hello%g1");
        assert(false); // 应该抛出异常
    } catch (const DecodeException& e) {
        assert(e.get_error_type() == DecodeErrorType::INVALID_HEX_CHAR);
        assert(e.get_position() == 6);
        std::cout << "  ✓ Invalid hex char (g): caught expected exception" << std::endl;
    }

    // 测试百分号后跟随另一个百分号
    try {
        decode("Hello%%1");
        assert(false); // 应该抛出异常
    } catch (const DecodeException& e) {
        assert(e.get_error_type() == DecodeErrorType::INVALID_HEX_CHAR);
        assert(e.get_position() == 6);
        std::cout << "  ✓ Invalid hex char (%): caught expected exception" << std::endl;
    }

    std::cout << "✓ Error handling tests passed!" << std::endl;
}

void test_case_insensitivity() {
    std::cout << "Testing case insensitivity..." << std::endl;

    // 测试大写十六进制
    std::string test1 = "Hello%20World%E4%B8%AD%E6%96%87";
    std::string decoded1 = decode(test1);
    assert(decoded1 == "Hello World中文");
    std::cout << "  ✓ Uppercase hex: passed" << std::endl;

    // 测试小写十六进制
    std::string test2 = "Hello%20World%e4%b8%ad%e6%96%87";
    std::string decoded2 = decode(test2);
    assert(decoded2 == "Hello World中文");
    std::cout << "  ✓ Lowercase hex: passed" << std::endl;

    // 测试混合大小写
    std::string test3 = "Hello%20World%E4%b8%Ad%e6%96%87";
    std::string decoded3 = decode(test3);
    assert(decoded3 == "Hello World中文");
    std::cout << "  ✓ Mixed case hex: passed" << std::endl;

    std::cout << "✓ Case insensitivity tests passed!" << std::endl;
}

int main() {
    std::cout << "===========================================" << std::endl;
    std::cout << "Starting URL Codec Library Tests" << std::endl;
    std::cout << "===========================================" << std::endl;

    try {
        test_basic_encode_decode();
        std::cout << std::endl;

        test_form_mode();
        std::cout << std::endl;

        test_utf8_support();
        std::cout << std::endl;

        test_error_handling();
        std::cout << std::endl;

        test_case_insensitivity();
        std::cout << std::endl;

        std::cout << "===========================================" << std::endl;
        std::cout << "All tests passed! URL Codec Library is working correctly." << std::endl;
        std::cout << "===========================================" << std::endl;

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}
