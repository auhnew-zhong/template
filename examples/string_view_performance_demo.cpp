/**
 * std::string_view 性能对比演示
 * 
 * 由于编译器不支持 C++17 的 std::string_view，
 * 本示例使用自定义的 simple_string_view 类来演示性能概念
 * 
 * 编译命令: g++ -std=c++14 -O2 string_view_performance_demo.cpp -o string_view_performance_demo
 */

#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <cstring>

// 自定义的简单 string_view 实现
class simple_string_view {
private:
    const char* data_;
    size_t size_;

public:
    // 构造函数
    simple_string_view() : data_(nullptr), size_(0) {}
    simple_string_view(const char* str) : data_(str), size_(strlen(str)) {}
    simple_string_view(const char* str, size_t len) : data_(str), size_(len) {}
    simple_string_view(const std::string& str) : data_(str.data()), size_(str.size()) {}

    // 基本操作
    const char* data() const { return data_; }
    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    
    char operator[](size_t pos) const { return data_[pos]; }
    
    simple_string_view substr(size_t pos, size_t len = std::string::npos) const {
        if (pos >= size_) return simple_string_view();
        size_t actual_len = (len == std::string::npos) ? size_ - pos : std::min(len, size_ - pos);
        return simple_string_view(data_ + pos, actual_len);
    }
    
    // 转换为 string（仅在必要时使用）
    std::string to_string() const {
        return std::string(data_, size_);
    }
};

// 性能测试辅助类
class PerformanceTimer {
private:
    std::chrono::high_resolution_clock::time_point start_time;
    
public:
    void start() {
        start_time = std::chrono::high_resolution_clock::now();
    }
    
    double elapsed_ms() {
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
        return duration.count() / 1000.0;
    }
};

// 测试数据
const std::string test_data = "The quick brown fox jumps over the lazy dog. "
                             "This is a test string for performance comparison. "
                             "We will use this string to demonstrate the performance "
                             "differences between std::string and string_view operations.";

// 1. 函数参数传递性能对比
void process_string_by_value(std::string str) {
    // 模拟一些字符串处理
    volatile size_t len = str.length();
    (void)len; // 避免未使用变量警告
}

void process_string_by_const_ref(const std::string& str) {
    // 模拟一些字符串处理
    volatile size_t len = str.length();
    (void)len;
}

void process_string_view(simple_string_view sv) {
    // 模拟一些字符串处理
    volatile size_t len = sv.size();
    (void)len;
}

void test_parameter_passing() {
    std::cout << "\n=== 函数参数传递性能对比 ===\n";
    
    const int iterations = 100000;
    PerformanceTimer timer;
    
    // 测试按值传递 std::string
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        process_string_by_value(test_data);
    }
    double string_by_value_time = timer.elapsed_ms();
    
    // 测试按常量引用传递 std::string
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        process_string_by_const_ref(test_data);
    }
    double string_by_ref_time = timer.elapsed_ms();
    
    // 测试传递 string_view
    simple_string_view sv(test_data);
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        process_string_view(sv);
    }
    double string_view_time = timer.elapsed_ms();
    
    std::cout << "std::string 按值传递: " << string_by_value_time << " ms\n";
    std::cout << "std::string 按引用传递: " << string_by_ref_time << " ms\n";
    std::cout << "string_view 传递: " << string_view_time << " ms\n";
    std::cout << "性能提升 (vs 按值): " << (string_by_value_time / string_view_time) << "x\n";
}

// 2. 子字符串操作性能对比
void test_substring_operations() {
    std::cout << "\n=== 子字符串操作性能对比 ===\n";
    
    const int iterations = 50000;
    PerformanceTimer timer;
    
    // 测试 std::string::substr
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        std::string sub = test_data.substr(10, 20);
        volatile size_t len = sub.length();
        (void)len;
    }
    double string_substr_time = timer.elapsed_ms();
    
    // 测试 string_view::substr
    simple_string_view sv(test_data);
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        simple_string_view sub = sv.substr(10, 20);
        volatile size_t len = sub.size();
        (void)len;
    }
    double string_view_substr_time = timer.elapsed_ms();
    
    std::cout << "std::string::substr: " << string_substr_time << " ms\n";
    std::cout << "string_view::substr: " << string_view_substr_time << " ms\n";
    std::cout << "性能提升: " << (string_substr_time / string_view_substr_time) << "x\n";
}

// 3. 字符串分割性能对比
std::vector<std::string> split_string(const std::string& str, char delimiter) {
    std::vector<std::string> result;
    size_t start = 0;
    size_t end = str.find(delimiter);
    
    while (end != std::string::npos) {
        result.push_back(str.substr(start, end - start));
        start = end + 1;
        end = str.find(delimiter, start);
    }
    result.push_back(str.substr(start));
    return result;
}

std::vector<simple_string_view> split_string_view(simple_string_view sv, char delimiter) {
    std::vector<simple_string_view> result;
    size_t start = 0;
    
    for (size_t i = 0; i < sv.size(); ++i) {
        if (sv[i] == delimiter) {
            if (i > start) {
                result.push_back(sv.substr(start, i - start));
            }
            start = i + 1;
        }
    }
    
    if (start < sv.size()) {
        result.push_back(sv.substr(start));
    }
    
    return result;
}

void test_string_splitting() {
    std::cout << "\n=== 字符串分割性能对比 ===\n";
    
    std::string text_to_split = "apple,banana,cherry,date,elderberry,fig,grape,honeydew,kiwi,lemon";
    const int iterations = 10000;
    PerformanceTimer timer;
    
    // 测试 std::string 分割
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        auto parts = split_string(text_to_split, ',');
        volatile size_t count = parts.size();
        (void)count;
    }
    double string_split_time = timer.elapsed_ms();
    
    // 测试 string_view 分割
    simple_string_view sv(text_to_split);
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        auto parts = split_string_view(sv, ',');
        volatile size_t count = parts.size();
        (void)count;
    }
    double string_view_split_time = timer.elapsed_ms();
    
    std::cout << "std::string 分割: " << string_split_time << " ms\n";
    std::cout << "string_view 分割: " << string_view_split_time << " ms\n";
    std::cout << "性能提升: " << (string_split_time / string_view_split_time) << "x\n";
}

// 4. 内存使用对比演示
void test_memory_usage() {
    std::cout << "\n=== 内存使用对比演示 ===\n";
    
    std::string original = "This is a very long string that we want to analyze";
    
    // 使用 std::string 存储子字符串
    std::vector<std::string> string_parts;
    for (size_t i = 0; i < original.length(); i += 5) {
        string_parts.push_back(original.substr(i, 5));
    }
    
    // 使用 string_view 存储子字符串
    simple_string_view sv(original);
    std::vector<simple_string_view> view_parts;
    for (size_t i = 0; i < sv.size(); i += 5) {
        view_parts.push_back(sv.substr(i, 5));
    }
    
    std::cout << "原始字符串长度: " << original.length() << " 字符\n";
    std::cout << "std::string 子字符串数量: " << string_parts.size() << "\n";
    std::cout << "string_view 子字符串数量: " << view_parts.size() << "\n";
    
    // 估算内存使用
    size_t string_memory = 0;
    for (const auto& s : string_parts) {
        string_memory += s.capacity(); // std::string 可能有额外的容量
    }
    
    size_t view_memory = view_parts.size() * sizeof(simple_string_view);
    
    std::cout << "std::string 估算内存使用: ~" << string_memory << " 字节\n";
    std::cout << "string_view 估算内存使用: ~" << view_memory << " 字节\n";
    std::cout << "内存节省: ~" << (string_memory - view_memory) << " 字节\n";
}

// 5. 实际应用场景：配置文件解析
class ConfigParser {
public:
    // 使用 std::string 的版本
    static std::string parse_value_string(const std::string& line) {
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            std::string value = line.substr(pos + 1);
            // 去除前后空格
            size_t start = value.find_first_not_of(" \t");
            size_t end = value.find_last_not_of(" \t");
            if (start != std::string::npos && end != std::string::npos) {
                return value.substr(start, end - start + 1);
            }
        }
        return "";
    }
    
    // 使用 string_view 的版本
    static simple_string_view parse_value_view(simple_string_view line) {
        for (size_t i = 0; i < line.size(); ++i) {
            if (line[i] == '=') {
                simple_string_view value = line.substr(i + 1);
                
                // 去除前后空格
                size_t start = 0;
                while (start < value.size() && (value[start] == ' ' || value[start] == '\t')) {
                    ++start;
                }
                
                size_t end = value.size();
                while (end > start && (value[end-1] == ' ' || value[end-1] == '\t')) {
                    --end;
                }
                
                return value.substr(start, end - start);
            }
        }
        return simple_string_view();
    }
};

void test_config_parsing() {
    std::cout << "\n=== 配置文件解析性能对比 ===\n";
    
    std::vector<std::string> config_lines = {
        "database_host = localhost",
        "database_port = 5432",
        "max_connections = 100",
        "timeout = 30",
        "debug_mode = true",
        "log_level = info",
        "cache_size = 1024",
        "enable_ssl = false"
    };
    
    const int iterations = 20000;
    PerformanceTimer timer;
    
    // 测试 std::string 版本
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        for (const auto& line : config_lines) {
            std::string value = ConfigParser::parse_value_string(line);
            volatile size_t len = value.length();
            (void)len;
        }
    }
    double string_parse_time = timer.elapsed_ms();
    
    // 测试 string_view 版本
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        for (const auto& line : config_lines) {
            simple_string_view sv(line);
            simple_string_view value = ConfigParser::parse_value_view(sv);
            volatile size_t len = value.size();
            (void)len;
        }
    }
    double view_parse_time = timer.elapsed_ms();
    
    std::cout << "std::string 配置解析: " << string_parse_time << " ms\n";
    std::cout << "string_view 配置解析: " << view_parse_time << " ms\n";
    std::cout << "性能提升: " << (string_parse_time / view_parse_time) << "x\n";
}

int main() {
    std::cout << "std::string_view 性能对比演示\n";
    std::cout << "==============================\n";
    std::cout << "注意：本示例使用自定义的 simple_string_view 类来演示概念\n";
    std::cout << "实际的 std::string_view 性能可能会更好\n";
    
    test_parameter_passing();
    test_substring_operations();
    test_string_splitting();
    test_memory_usage();
    test_config_parsing();
    
    std::cout << "\n=== 性能总结 ===\n";
    std::cout << "1. 函数参数传递：string_view 避免了不必要的拷贝\n";
    std::cout << "2. 子字符串操作：string_view 是零拷贝操作\n";
    std::cout << "3. 字符串分割：string_view 减少内存分配\n";
    std::cout << "4. 内存使用：string_view 显著减少内存占用\n";
    std::cout << "5. 实际应用：在文本处理场景中性能提升明显\n";
    
    std::cout << "\n=== 使用建议 ===\n";
    std::cout << "• 函数参数优先使用 string_view（只读操作）\n";
    std::cout << "• 文本解析和分析场景使用 string_view\n";
    std::cout << "• 需要修改字符串时仍使用 std::string\n";
    std::cout << "• 注意 string_view 的生命周期管理\n";
    
    return 0;
}