#include "url_codec.h"
#include <iostream>
#include <string>

void test_encode_decode() {
    // 测试RFC3986标准编码
    std::string test1 = "Hello World! 你好，世界！";
    std::string encoded1 = URLCodec::encode(test1, URLCodec::SpaceMode::RFC3986);
    std::string decoded1 = URLCodec::decode(encoded1, URLCodec::SpaceMode::RFC3986);

    std::cout << "测试1 - RFC3986标准编码：" << std::endl;
    std::cout << "原始字符串: " << test1 << std::endl;
    std::cout << "编码后: " << encoded1 << std::endl;
    std::cout << "解码后: " << decoded1 << std::endl;
    std::cout << "结果一致: " << (test1 == decoded1 ? "是" : "否") << std::endl;
    std::cout << std::endl;

    // 测试表单编码
    std::string test2 = "name=John Doe&age=30&city=New York";
    std::string encoded2 = URLCodec::encode(test2, URLCodec::SpaceMode::Form);
    std::string decoded2 = URLCodec::decode(encoded2, URLCodec::SpaceMode::Form);

    std::cout << "测试2 - 表单编码：" << std::endl;
    std::cout << "原始字符串: " << test2 << std::endl;
    std::cout << "编码后: " << encoded2 << std::endl;
    std::cout << "解码后: " << decoded2 << std::endl;
    std::cout << "结果一致: " << (test2 == decoded2 ? "是" : "否") << std::endl;
    std::cout << std::endl;

    // 测试特殊字符
    std::string test3 = "!@#$%^&*()_+-=[]{}|\\;:'\"<>,./?";
    std::string encoded3 = URLCodec::encode(test3);
    std::string decoded3 = URLCodec::decode(encoded3);

    std::cout << "测试3 - 特殊字符：" << std::endl;
    std::cout << "原始字符串: " << test3 << std::endl;
    std::cout << "编码后: " << encoded3 << std::endl;
    std::cout << "解码后: " << decoded3 << std::endl;
    std::cout << "结果一致: " << (test3 == decoded3 ? "是" : "否") << std::endl;
    std::cout << std::endl;

    // 测试错误处理
    std::cout << "测试4 - 错误处理：" << std::endl;
    
    // 测试%位于字符串末尾
    try {
        std::string decoded = URLCodec::decode("test%");
        std::cout << "错误：%位于字符串末尾应该抛出异常，但没有抛出" << std::endl;
    } catch (const URLCodec::DecodeError& e) {
        std::cout << "正确：捕获到异常 - " << e.what() << std::endl;
    }

    // 测试%后跟非十六进制字符
    try {
        std::string decoded = URLCodec::decode("test%G1");
        std::cout << "错误：%后跟非十六进制字符应该抛出异常，但没有抛出" << std::endl;
    } catch (const URLCodec::DecodeError& e) {
        std::cout << "正确：捕获到异常 - " << e.what() << std::endl;
    }

    std::cout << std::endl;

    // 测试UTF8字符
    std::string test5 = "中文测试：你好，世界！";
    std::string encoded5 = URLCodec::encode(test5);
    std::string decoded5 = URLCodec::decode(encoded5);

    std::cout << "测试5 - UTF8字符：" << std::endl;
    std::cout << "原始字符串: " << test5 << std::endl;
    std::cout << "编码后: " << encoded5 << std::endl;
    std::cout << "解码后: " << decoded5 << std::endl;
    std::cout << "结果一致: " << (test5 == decoded5 ? "是" : "否") << std::endl;
    std::cout << std::endl;

    std::cout << "所有测试完成！" << std::endl;
}

int main() {
    test_encode_decode();
    return 0;
}
