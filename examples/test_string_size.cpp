#include <iostream>
#include <string>
#include <cstring>

int main() {
    std::cout << "=== std::string 大小分析 ===" << std::endl;
    
    // 1. 基本大小信息
    std::cout << "sizeof(std::string): " << sizeof(std::string) << " 字节" << std::endl;
    std::cout << "sizeof(char*): " << sizeof(char*) << " 字节" << std::endl;
    std::cout << "sizeof(size_t): " << sizeof(size_t) << " 字节" << std::endl;
    
    // 2. 不同长度字符串的大小
    std::string empty_str;
    std::string short_str("Hello");
    std::string medium_str("This is a medium length string");
    std::string long_str("This is a very long string that should exceed the small string optimization buffer size and force heap allocation");
    
    std::cout << "\n=== 字符串实例大小 ===" << std::endl;
    std::cout << "空字符串 sizeof: " << sizeof(empty_str) << " 字节" << std::endl;
    std::cout << "短字符串 sizeof: " << sizeof(short_str) << " 字节" << std::endl;
    std::cout << "中等字符串 sizeof: " << sizeof(medium_str) << " 字节" << std::endl;
    std::cout << "长字符串 sizeof: " << sizeof(long_str) << " 字节" << std::endl;
    
    // 3. 字符串内容长度
    std::cout << "\n=== 字符串内容长度 ===" << std::endl;
    std::cout << "空字符串长度: " << empty_str.length() << std::endl;
    std::cout << "短字符串长度: " << short_str.length() << std::endl;
    std::cout << "中等字符串长度: " << medium_str.length() << std::endl;
    std::cout << "长字符串长度: " << long_str.length() << std::endl;
    
    // 4. 字符串容量
    std::cout << "\n=== 字符串容量 ===" << std::endl;
    std::cout << "空字符串容量: " << empty_str.capacity() << std::endl;
    std::cout << "短字符串容量: " << short_str.capacity() << std::endl;
    std::cout << "中等字符串容量: " << medium_str.capacity() << std::endl;
    std::cout << "长字符串容量: " << long_str.capacity() << std::endl;
    
    // 5. 分析 std::string 的内部结构
    std::cout << "\n=== std::string 内部结构分析 ===" << std::endl;
    std::cout << "std::string 通常包含以下成员:" << std::endl;
    std::cout << "1. 指向字符数据的指针 (8 字节)" << std::endl;
    std::cout << "2. 字符串长度 (8 字节)" << std::endl;
    std::cout << "3. 容量或小字符串优化缓冲区 (16 字节)" << std::endl;
    std::cout << "总计: 8 + 8 + 16 = 32 字节" << std::endl;
    
    // 6. 验证临时字符串
    std::cout << "\n=== 临时字符串对象 ===" << std::endl;
    std::cout << "std::string(\"Hello\") 的 sizeof: " << sizeof(std::string("Hello")) << " 字节" << std::endl;
    
    return 0;
}