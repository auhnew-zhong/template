/**
 * @file string_view_concepts_demo.cpp
 * @brief std::string_view 概念演示程序
 * 
 * 由于编译器可能不支持 C++17 的 std::string_view，
 * 本文件通过自定义的 simple_string_view 类来演示相关概念：
 * - 零拷贝字符串视图的基本原理
 * - 与传统字符串操作的性能对比
 * - 实际应用场景和最佳实践
 * - 常见陷阱和安全使用方法
 * 
 * 编译命令: g++ -std=c++11 -O2 string_view_concepts_demo.cpp -o string_view_concepts_demo
 * 
 * @author C++ Templates Demo
 * @date 2024
 */

#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <algorithm>
#include <sstream>
#include <cassert>
#include <cctype>
#include <cstring>

namespace string_view_demo {

// ========== 自定义 string_view 实现 ==========

class simple_string_view {
private:
    const char* data_;
    size_t size_;

public:
    // 构造函数
    simple_string_view() : data_(nullptr), size_(0) {}
    
    simple_string_view(const char* str) 
        : data_(str), size_(str ? std::strlen(str) : 0) {}
    
    simple_string_view(const char* str, size_t len) 
        : data_(str), size_(len) {}
    
    simple_string_view(const std::string& str) 
        : data_(str.data()), size_(str.size()) {}
    
    // 基本访问方法
    const char* data() const { return data_; }
    size_t size() const { return size_; }
    size_t length() const { return size_; }
    bool empty() const { return size_ == 0; }
    
    // 元素访问
    char operator[](size_t pos) const { return data_[pos]; }
    char front() const { return data_[0]; }
    char back() const { return data_[size_ - 1]; }
    
    // 子字符串
    simple_string_view substr(size_t pos = 0, size_t len = std::string::npos) const {
        if (pos >= size_) return simple_string_view();
        size_t actual_len = (len == std::string::npos) ? size_ - pos : std::min(len, size_ - pos);
        return simple_string_view(data_ + pos, actual_len);
    }
    
    // 修改操作
    void remove_prefix(size_t n) {
        if (n >= size_) {
            data_ = nullptr;
            size_ = 0;
        } else {
            data_ += n;
            size_ -= n;
        }
    }
    
    void remove_suffix(size_t n) {
        if (n >= size_) {
            size_ = 0;
        } else {
            size_ -= n;
        }
    }
    
    // 查找操作
    size_t find(char c, size_t pos = 0) const {
        if (pos >= size_) return std::string::npos;
        
        for (size_t i = pos; i < size_; ++i) {
            if (data_[i] == c) return i;
        }
        return std::string::npos;
    }
    
    size_t find(const char* str, size_t pos = 0) const {
        if (!str || pos >= size_) return std::string::npos;
        
        size_t str_len = std::strlen(str);
        if (str_len == 0) return pos;
        if (str_len > size_ - pos) return std::string::npos;
        
        for (size_t i = pos; i <= size_ - str_len; ++i) {
            if (std::strncmp(data_ + i, str, str_len) == 0) {
                return i;
            }
        }
        return std::string::npos;
    }
    
    // 比较操作
    bool operator==(const simple_string_view& other) const {
        if (size_ != other.size_) return false;
        return std::strncmp(data_, other.data_, size_) == 0;
    }
    
    bool operator!=(const simple_string_view& other) const {
        return !(*this == other);
    }
    
    // 转换为 string
    std::string to_string() const {
        return std::string(data_, size_);
    }
    
    // 输出流操作
    friend std::ostream& operator<<(std::ostream& os, const simple_string_view& sv) {
        if (sv.data_ && sv.size_ > 0) {
            os.write(sv.data_, sv.size_);
        }
        return os;
    }
};

// ========== 1. 基本用法演示 ==========

namespace basic_usage {
    
    void demonstrate_construction() {
        std::cout << "=== simple_string_view 构造方式演示 ===" << std::endl;
        
        // 1. 从字符串字面量构造
        simple_string_view sv1 = "Hello, World!";
        std::cout << "从字面量: " << sv1 << std::endl;
        
        // 2. 从 std::string 构造
        std::string str = "std::string example";
        simple_string_view sv2 = str;
        std::cout << "从 std::string: " << sv2 << std::endl;
        
        // 3. 从 C 风格字符串构造
        const char* c_str = "C-style string";
        simple_string_view sv3(c_str);
        std::cout << "从 C 字符串: " << sv3 << std::endl;
        
        // 4. 指定长度构造
        simple_string_view sv4(c_str, 7);  // 只取前7个字符
        std::cout << "指定长度: " << sv4 << std::endl;
        
        // 5. 子字符串构造
        simple_string_view sv5 = sv1.substr(7, 5);  // "World"
        std::cout << "子字符串: " << sv5 << std::endl;
        
        std::cout << std::endl;
    }
    
    void demonstrate_basic_operations() {
        std::cout << "=== 基本操作演示 ===" << std::endl;
        
        simple_string_view sv = "Hello, C++ World!";
        
        // 访问操作
        std::cout << "字符串: " << sv << std::endl;
        std::cout << "长度: " << sv.size() << std::endl;
        std::cout << "是否为空: " << std::boolalpha << sv.empty() << std::endl;
        std::cout << "第一个字符: " << sv.front() << std::endl;
        std::cout << "最后一个字符: " << sv.back() << std::endl;
        std::cout << "第7个字符: " << sv[7] << std::endl;
        
        // 查找操作
        std::cout << "查找 'C++': " << sv.find("C++") << std::endl;
        std::cout << "查找 'o' 从位置5开始: " << sv.find('o', 5) << std::endl;
        
        // 比较操作
        simple_string_view sv2 = "Hello, C++ World!";
        std::cout << "与相同字符串比较: " << (sv == sv2) << std::endl;
        
        std::cout << std::endl;
    }
    
    void demonstrate_modification_operations() {
        std::cout << "=== 修改操作演示 ===" << std::endl;
        
        simple_string_view sv = "  Hello, World!  ";
        std::cout << "原始字符串: '" << sv << "' (长度: " << sv.size() << ")" << std::endl;
        
        // 移除前缀
        sv.remove_prefix(2);
        std::cout << "移除前缀2字符: '" << sv << "' (长度: " << sv.size() << ")" << std::endl;
        
        // 移除后缀
        sv.remove_suffix(2);
        std::cout << "移除后缀2字符: '" << sv << "' (长度: " << sv.size() << ")" << std::endl;
        
        // 子字符串操作
        simple_string_view word = sv.substr(0, 5);  // "Hello"
        std::cout << "提取子字符串: '" << word << "'" << std::endl;
        
        std::cout << std::endl;
    }
    
    void demonstrate() {
        demonstrate_construction();
        demonstrate_basic_operations();
        demonstrate_modification_operations();
    }
}

// ========== 2. 性能对比演示 ==========

namespace performance_comparison {
    
    // 测试函数：使用 std::string 参数
    void process_with_string(const std::string& str) {
        // 模拟一些字符串处理
        volatile size_t len = str.length();
        volatile char first = str.empty() ? '\0' : str[0];
        (void)len; (void)first;  // 避免未使用变量警告
    }
    
    // 测试函数：使用 simple_string_view 参数
    void process_with_string_view(simple_string_view sv) {
        // 相同的字符串处理
        volatile size_t len = sv.length();
        volatile char first = sv.empty() ? '\0' : sv[0];
        (void)len; (void)first;  // 避免未使用变量警告
    }
    
    void benchmark_function_calls() {
        std::cout << "=== 函数调用性能对比 ===" << std::endl;
        
        const int iterations = 1000000;
        std::vector<std::string> test_strings;
        
        // 准备测试数据
        for (int i = 0; i < 100; ++i) {
            test_strings.push_back("Test string number " + std::to_string(i));
        }
        
        // 测试 std::string 参数
        auto start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < iterations; ++i) {
            process_with_string(test_strings[i % test_strings.size()]);
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto string_time = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        
        // 测试 simple_string_view 参数
        start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < iterations; ++i) {
            process_with_string_view(test_strings[i % test_strings.size()]);
        }
        end = std::chrono::high_resolution_clock::now();
        auto string_view_time = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        
        std::cout << "std::string 参数耗时: " << string_time.count() << " 微秒" << std::endl;
        std::cout << "simple_string_view 参数耗时: " << string_view_time.count() << " 微秒" << std::endl;
        
        if (string_view_time.count() > 0) {
            double speedup = static_cast<double>(string_time.count()) / string_view_time.count();
            std::cout << "性能提升: " << speedup << "x" << std::endl;
        }
        
        std::cout << std::endl;
    }
    
    void benchmark_substring_operations() {
        std::cout << "=== 子字符串操作性能对比 ===" << std::endl;
        
        const std::string large_string(10000, 'A');  // 10KB 字符串
        const int iterations = 100000;
        
        // 测试 std::string::substr (会拷贝)
        auto start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < iterations; ++i) {
            volatile auto sub = large_string.substr(1000, 100);
            (void)sub;
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto string_substr_time = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        
        // 测试 simple_string_view::substr (零拷贝)
        simple_string_view sv = large_string;
        start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < iterations; ++i) {
            volatile auto sub = sv.substr(1000, 100);
            (void)sub;
        }
        end = std::chrono::high_resolution_clock::now();
        auto string_view_substr_time = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        
        std::cout << "std::string::substr 耗时: " << string_substr_time.count() << " 微秒" << std::endl;
        std::cout << "simple_string_view::substr 耗时: " << string_view_substr_time.count() << " 微秒" << std::endl;
        
        if (string_view_substr_time.count() > 0) {
            double speedup = static_cast<double>(string_substr_time.count()) / string_view_substr_time.count();
            std::cout << "性能提升: " << speedup << "x" << std::endl;
        }
        
        std::cout << std::endl;
    }
    
    void demonstrate() {
        benchmark_function_calls();
        benchmark_substring_operations();
    }
}

// ========== 3. 实际应用场景 ==========

namespace practical_applications {
    
    // 场景1：字符串分割
    std::vector<simple_string_view> split(simple_string_view text, char delimiter) {
        std::vector<simple_string_view> result;
        size_t start = 0;
        size_t end = text.find(delimiter);
        
        while (end != std::string::npos) {
            if (end > start) {  // 避免空字符串
                result.push_back(text.substr(start, end - start));
            }
            start = end + 1;
            end = text.find(delimiter, start);
        }
        
        if (start < text.length()) {
            result.push_back(text.substr(start));
        }
        
        return result;
    }
    
    // 场景2：字符串修剪
    simple_string_view trim(simple_string_view sv) {
        // 移除前导空白
        while (!sv.empty() && std::isspace(sv.front())) {
            sv.remove_prefix(1);
        }
        
        // 移除尾随空白
        while (!sv.empty() && std::isspace(sv.back())) {
            sv.remove_suffix(1);
        }
        
        return sv;
    }
    
    // 场景3：配置文件解析
    class SimpleConfigParser {
    public:
        struct KeyValue {
            simple_string_view key;
            simple_string_view value;
        };
        
        static KeyValue parse_line(simple_string_view line) {
            line = trim(line);
            
            // 跳过注释和空行
            if (line.empty() || line[0] == '#') {
                return {simple_string_view(), simple_string_view()};
            }
            
            auto pos = line.find('=');
            if (pos == std::string::npos) {
                return {simple_string_view(), simple_string_view()};
            }
            
            auto key = trim(line.substr(0, pos));
            auto value = trim(line.substr(pos + 1));
            
            return {key, value};
        }
    };
    
    // 场景4：高效的字符串搜索
    class TextSearcher {
    public:
        static std::vector<size_t> find_all_occurrences(simple_string_view text, const char* pattern) {
            std::vector<size_t> positions;
            size_t pos = 0;
            
            while ((pos = text.find(pattern, pos)) != std::string::npos) {
                positions.push_back(pos);
                pos += std::strlen(pattern);
            }
            
            return positions;
        }
        
        static bool contains_word(simple_string_view text, const char* word) {
            size_t word_len = std::strlen(word);
            size_t pos = 0;
            
            while ((pos = text.find(word, pos)) != std::string::npos) {
                // 检查是否是完整单词
                bool word_start = (pos == 0) || !std::isalnum(text[pos - 1]);
                bool word_end = (pos + word_len == text.length()) || 
                               !std::isalnum(text[pos + word_len]);
                
                if (word_start && word_end) {
                    return true;
                }
                
                pos += word_len;
            }
            
            return false;
        }
    };
    
    // 场景5：模板函数优化
    template<typename StringLike>
    bool starts_with_ignore_case(const StringLike& text, const char* prefix) {
        simple_string_view sv = text;  // 统一转换为 string_view
        size_t prefix_len = std::strlen(prefix);
        
        if (sv.length() < prefix_len) {
            return false;
        }
        
        for (size_t i = 0; i < prefix_len; ++i) {
            if (std::tolower(sv[i]) != std::tolower(prefix[i])) {
                return false;
            }
        }
        
        return true;
    }
    
    void demonstrate_string_splitting() {
        std::cout << "=== 字符串分割演示 ===" << std::endl;
        
        std::string text = "apple,banana,cherry,date,elderberry";
        auto parts = split(text, ',');
        
        std::cout << "原始字符串: " << text << std::endl;
        std::cout << "分割结果: ";
        for (const auto& part : parts) {
            std::cout << "'" << part << "' ";
        }
        std::cout << std::endl << std::endl;
    }
    
    void demonstrate_string_trimming() {
        std::cout << "=== 字符串修剪演示 ===" << std::endl;
        
        std::vector<std::string> test_strings = {
            "  hello world  ",
            "\t\n  trimmed  \r\n",
            "no_spaces",
            "   ",
            ""
        };
        
        for (const auto& str : test_strings) {
            auto trimmed = trim(str);
            std::cout << "原始: '" << str << "' -> 修剪后: '" << trimmed << "'" << std::endl;
        }
        
        std::cout << std::endl;
    }
    
    void demonstrate_config_parsing() {
        std::cout << "=== 配置文件解析演示 ===" << std::endl;
        
        std::vector<std::string> config_lines = {
            "# 这是注释",
            "host = localhost",
            "port = 8080",
            "  database = mydb  ",
            "# 另一个注释",
            "timeout=30",
            "",
            "invalid_line_without_equals"
        };
        
        for (const auto& line : config_lines) {
            auto kv = SimpleConfigParser::parse_line(line);
            if (!kv.key.empty()) {
                std::cout << "键: '" << kv.key << "', 值: '" << kv.value << "'" << std::endl;
            }
        }
        
        std::cout << std::endl;
    }
    
    void demonstrate_text_searching() {
        std::cout << "=== 文本搜索演示 ===" << std::endl;
        
        std::string text = "The quick brown fox jumps over the lazy dog. The fox is quick.";
        
        // 查找所有 "the" 的位置
        auto positions = TextSearcher::find_all_occurrences(text, "the");
        std::cout << "文本: " << text << std::endl;
        std::cout << "查找 'the' 的位置: ";
        for (size_t pos : positions) {
            std::cout << pos << " ";
        }
        std::cout << std::endl;
        
        // 查找完整单词
        std::cout << "包含单词 'fox': " << std::boolalpha 
                  << TextSearcher::contains_word(text, "fox") << std::endl;
        std::cout << "包含单词 'the': " << std::boolalpha 
                  << TextSearcher::contains_word(text, "the") << std::endl;
        
        std::cout << std::endl;
    }
    
    void demonstrate_template_optimization() {
        std::cout << "=== 模板函数优化演示 ===" << std::endl;
        
        std::string str = "Hello World";
        const char* c_str = "Hello World";
        simple_string_view sv = "Hello World";
        
        std::cout << "测试字符串前缀匹配 (忽略大小写):" << std::endl;
        std::cout << "std::string: " << starts_with_ignore_case(str, "hello") << std::endl;
        std::cout << "C 字符串: " << starts_with_ignore_case(c_str, "hello") << std::endl;
        std::cout << "string_view: " << starts_with_ignore_case(sv, "hello") << std::endl;
        
        std::cout << std::endl;
    }
    
    void demonstrate() {
        demonstrate_string_splitting();
        demonstrate_string_trimming();
        demonstrate_config_parsing();
        demonstrate_text_searching();
        demonstrate_template_optimization();
    }
}

// ========== 4. 常见陷阱演示 ==========

namespace common_pitfalls {
    
    // 陷阱1：悬空指针
    simple_string_view dangerous_function() {
        std::string temp = "temporary string";
        return temp;  // ❌ 危险：temp 在函数结束时被销毁
    }
    
    simple_string_view safe_function() {
        return "literal string";  // ✅ 安全：字面量有静态存储期
    }
    
    void demonstrate_dangling_pointer() {
        std::cout << "=== 悬空指针陷阱演示 ===" << std::endl;
        
        // 安全的用法
        auto safe_sv = safe_function();
        std::cout << "安全的 string_view: " << safe_sv << std::endl;
        
        // 危险的用法（注释掉以避免未定义行为）
        // auto dangerous_sv = dangerous_function();
        // std::cout << "危险的 string_view: " << dangerous_sv << std::endl;  // 未定义行为
        
        std::cout << "注意：dangerous_function 返回的 string_view 指向已销毁的对象" << std::endl;
        std::cout << std::endl;
    }
    
    void demonstrate_string_modification() {
        std::cout << "=== 底层字符串修改陷阱演示 ===" << std::endl;
        
        std::string str = "original string";
        simple_string_view sv = str;
        
        std::cout << "原始 string_view: " << sv << std::endl;
        
        // 修改底层字符串
        str = "modified string";
        
        // 此时 sv 可能指向无效内存或旧内容
        std::cout << "修改底层字符串后，string_view 可能无效" << std::endl;
        std::cout << "当前 string: " << str << std::endl;
        // 注意：访问 sv 可能导致未定义行为，这里不演示
        
        std::cout << std::endl;
    }
    
    void demonstrate_null_termination() {
        std::cout << "=== 空终止符陷阱演示 ===" << std::endl;
        
        simple_string_view sv = "hello world";
        sv.remove_suffix(6);  // 现在 sv 是 "hello"
        
        std::cout << "string_view 内容: " << sv << std::endl;
        std::cout << "string_view 长度: " << sv.length() << std::endl;
        
        // ❌ 危险：data() 可能不以 '\0' 结尾
        std::cout << "注意：sv.data() 可能不是空终止的字符串" << std::endl;
        
        // ✅ 安全：转换为 string
        std::string safe_str = sv.to_string();
        std::cout << "安全的转换: " << safe_str << std::endl;
        
        std::cout << std::endl;
    }
    
    void demonstrate() {
        demonstrate_dangling_pointer();
        demonstrate_string_modification();
        demonstrate_null_termination();
    }
}

// ========== 5. 最佳实践演示 ==========

namespace best_practices {
    
    // 最佳实践1：函数参数设计
    
    // ✅ 推荐：只读字符串参数使用 string_view
    void log_message(simple_string_view message) {
        std::cout << "[LOG] " << message << std::endl;
    }
    
    // ✅ 需要修改时使用 string&
    void to_uppercase(std::string& text) {
        std::transform(text.begin(), text.end(), text.begin(), ::toupper);
    }
    
    // ✅ 需要拷贝时使用 string
    std::string create_greeting(simple_string_view name) {
        return "Hello, " + name.to_string() + "!";
    }
    
    // 最佳实践2：返回值设计
    class TextProcessor {
        std::string data_;
        
    public:
        TextProcessor(std::string data) : data_(data) {}
        
        // ✅ 返回成员变量的视图
        simple_string_view get_data() const { 
            return data_; 
        }
        
        // ✅ 返回处理后的新字符串
        std::string get_processed_data() const {
            std::string result = data_;
            std::transform(result.begin(), result.end(), result.begin(), ::toupper);
            return result;
        }
    };
    
    // 最佳实践3：与 C API 安全交互
    void safe_c_api_call(simple_string_view sv) {
        // 方法1：总是转换为 string
        std::string null_terminated = sv.to_string();
        // c_function(null_terminated.c_str());  // 假设的 C 函数
        std::cout << "调用 C API，参数: " << null_terminated << std::endl;
    }
    
    void demonstrate_function_parameters() {
        std::cout << "=== 函数参数最佳实践演示 ===" << std::endl;
        
        // 可以接受多种字符串类型
        log_message("字面量字符串");
        log_message(std::string("std::string"));
        
        std::string text = "hello world";
        log_message(text);
        
        // 修改字符串
        to_uppercase(text);
        std::cout << "转换为大写: " << text << std::endl;
        
        // 创建新字符串
        auto greeting = create_greeting("Alice");
        std::cout << "问候语: " << greeting << std::endl;
        
        std::cout << std::endl;
    }
    
    void demonstrate_return_values() {
        std::cout << "=== 返回值最佳实践演示 ===" << std::endl;
        
        TextProcessor processor("sample text data");
        
        // 获取数据视图
        auto data_view = processor.get_data();
        std::cout << "数据视图: " << data_view << std::endl;
        
        // 获取处理后的数据
        auto processed = processor.get_processed_data();
        std::cout << "处理后的数据: " << processed << std::endl;
        
        std::cout << std::endl;
    }
    
    void demonstrate_c_api_interaction() {
        std::cout << "=== C API 交互最佳实践演示 ===" << std::endl;
        
        simple_string_view sv = "Hello, C API!";
        safe_c_api_call(sv);
        
        // 演示子字符串的安全处理
        simple_string_view sub = sv.substr(0, 5);
        safe_c_api_call(sub);
        
        std::cout << std::endl;
    }
    
    void demonstrate() {
        demonstrate_function_parameters();
        demonstrate_return_values();
        demonstrate_c_api_interaction();
    }
}

} // namespace string_view_demo

// ========== 主函数：演示所有功能 ==========

int main() {
    std::cout << "🚀 std::string_view 概念演示程序" << std::endl;
    std::cout << "=================================" << std::endl << std::endl;
    
    // 1. 基本用法
    string_view_demo::basic_usage::demonstrate();
    
    // 2. 性能对比
    string_view_demo::performance_comparison::demonstrate();
    
    // 3. 实际应用场景
    string_view_demo::practical_applications::demonstrate();
    
    // 4. 常见陷阱
    string_view_demo::common_pitfalls::demonstrate();
    
    // 5. 最佳实践
    string_view_demo::best_practices::demonstrate();
    
    std::cout << "🎯 演示完成！" << std::endl;
    std::cout << "string_view 的核心价值：" << std::endl;
    std::cout << "✅ 零拷贝字符串操作，提升性能" << std::endl;
    std::cout << "✅ 统一的字符串接口，提高兼容性" << std::endl;
    std::cout << "✅ 轻量级设计，减少内存开销" << std::endl;
    std::cout << "⚠️  注意生命周期管理，避免悬空指针" << std::endl;
    std::cout << "⚠️  与 C API 交互时需要空终止符" << std::endl;
    
    return 0;
}