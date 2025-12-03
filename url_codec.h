#ifndef URL_CODEC_H
#define URL_CODEC_H

#include <string>
#include <stdexcept>

namespace url {

/**
 * @brief URL编码/解码选项
 */
enum class EncodeMode {
    RFC3986,      // 严格遵循RFC3986标准，空格编码为%20
    FormData      // 兼容HTML表单，空格编码为+
};

/**
 * @brief URL编码错误类型
 */
enum class DecodeErrorType {
    INVALID_PERCENT,     // 百分号位于字符串末尾
    INVALID_HEX_CHAR,    // 百分号后跟随非法十六进制字符
    UNKNOWN_ERROR        // 未知错误
};

/**
 * @brief URL解码异常类
 */
class DecodeException : public std::runtime_error {
private:
    DecodeErrorType error_type_;
    size_t position_;

public:
    /**
     * @brief 构造函数
     * @param error_type 错误类型
     * @param position 错误发生的位置
     */
    DecodeException(DecodeErrorType error_type, size_t position);

    /**
     * @brief 获取错误类型
     * @return 错误类型
     */
    DecodeErrorType get_error_type() const;

    /**
     * @brief 获取错误发生的位置
     * @return 错误位置（索引）
     */
    size_t get_position() const;
};

/**
 * @brief URL编码函数
 * @param input 输入字符串（UTF-8编码）
 * @param mode 编码模式
 * @return 编码后的字符串
 */
std::string encode(const std::string& input, EncodeMode mode = EncodeMode::RFC3986);

/**
 * @brief URL解码函数
 * @param input 输入字符串
 * @param mode 解码模式
 * @return 解码后的字符串（UTF-8编码）
 * @throws DecodeException 当输入格式错误时抛出
 */
std::string decode(const std::string& input, EncodeMode mode = EncodeMode::RFC3986);

} // namespace url

#endif // URL_CODEC_H
