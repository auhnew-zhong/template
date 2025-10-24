/**
 * 模板性能测试示例
 * 对比不同模板技术的性能表现
 */

#include <iostream>
#include <chrono>
#include <vector>
#include <string>
#include <functional>

// 性能测试工具类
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

// 1. 编译时 vs 运行时计算对比
template<int N>
struct CompileTimeFactorial {
    static constexpr long long value = N * CompileTimeFactorial<N-1>::value;
};

template<>
struct CompileTimeFactorial<0> {
    static constexpr long long value = 1;
};

long long runtime_factorial(int n) {
    if (n <= 0) return 1;
    long long result = 1;
    for (int i = 1; i <= n; ++i) {
        result *= i;
    }
    return result;
}

// 2. 模板特化 vs 条件分支对比
template<typename T>
struct TemplateProcessor {
    static void process(const T& value) {
        std::cout << "通用处理: " << value << std::endl;
    }
};

template<>
struct TemplateProcessor<int> {
    static void process(const int& value) {
        std::cout << "整数特化处理: " << value << std::endl;
    }
};

template<>
struct TemplateProcessor<std::string> {
    static void process(const std::string& value) {
        std::cout << "字符串特化处理: " << value << std::endl;
    }
};

void runtime_processor(const std::string& type, const std::string& value) {
    if (type == "int") {
        std::cout << "整数运行时处理: " << value << std::endl;
    } else if (type == "string") {
        std::cout << "字符串运行时处理: " << value << std::endl;
    } else {
        std::cout << "通用运行时处理: " << value << std::endl;
    }
}

// 3. 内联模板函数 vs 函数指针对比
template<typename T>
inline T template_add(T a, T b) {
    return a + b;
}

int (*function_ptr_add)(int, int) = [](int a, int b) { return a + b; };

std::function<int(int, int)> std_function_add = [](int a, int b) { return a + b; };

// 4. 编译时字符串处理 vs 运行时字符串处理
template<char... Chars>
struct CompileTimeString {
    static constexpr char value[] = {Chars..., '\0'};
    static constexpr size_t length = sizeof...(Chars);
    
    static constexpr size_t count_char(char c) {
        size_t count = 0;
        for (size_t i = 0; i < length; ++i) {
            if (value[i] == c) ++count;
        }
        return count;
    }
};

template<char... Chars>
constexpr char CompileTimeString<Chars...>::value[];

size_t runtime_count_char(const std::string& str, char c) {
    size_t count = 0;
    for (char ch : str) {
        if (ch == c) ++count;
    }
    return count;
}

// 5. 容器操作性能对比
template<typename Container>
void template_sum_container(const Container& container) {
    typename Container::value_type sum{};
    for (const auto& item : container) {
        sum += item;
    }
    // 结果被优化掉，避免影响测试
    volatile auto result = sum;
    (void)result;
}

void runtime_sum_vector(const std::vector<int>& vec) {
    int sum = 0;
    for (int item : vec) {
        sum += item;
    }
    volatile int result = sum;
    (void)result;
}

// 性能测试函数
void test_compile_time_vs_runtime() {
    std::cout << "\n=== 编译时 vs 运行时计算性能对比 ===" << std::endl;
    
    PerformanceTimer timer;
    const int iterations = 1000000;
    
    // 编译时计算（实际上在编译时已完成）
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        volatile auto result = CompileTimeFactorial<10>::value;
        (void)result;
    }
    double compile_time_ms = timer.elapsed_ms();
    
    // 运行时计算
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        volatile auto result = runtime_factorial(10);
        (void)result;
    }
    double runtime_ms = timer.elapsed_ms();
    
    std::cout << "编译时阶乘 (10!): " << CompileTimeFactorial<10>::value << std::endl;
    std::cout << "运行时阶乘 (10!): " << runtime_factorial(10) << std::endl;
    std::cout << "编译时访问耗时: " << compile_time_ms << " ms" << std::endl;
    std::cout << "运行时计算耗时: " << runtime_ms << " ms" << std::endl;
    std::cout << "性能提升: " << (runtime_ms / compile_time_ms) << "x" << std::endl;
}

void test_function_call_performance() {
    std::cout << "\n=== 函数调用性能对比 ===" << std::endl;
    
    PerformanceTimer timer;
    const int iterations = 10000000;
    
    // 模板内联函数
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        volatile int result = template_add(i, i + 1);
        (void)result;
    }
    double template_ms = timer.elapsed_ms();
    
    // 函数指针
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        volatile int result = function_ptr_add(i, i + 1);
        (void)result;
    }
    double function_ptr_ms = timer.elapsed_ms();
    
    // std::function
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        volatile int result = std_function_add(i, i + 1);
        (void)result;
    }
    double std_function_ms = timer.elapsed_ms();
    
    std::cout << "模板内联函数耗时: " << template_ms << " ms" << std::endl;
    std::cout << "函数指针耗时: " << function_ptr_ms << " ms" << std::endl;
    std::cout << "std::function耗时: " << std_function_ms << " ms" << std::endl;
    std::cout << "函数指针 vs 模板: " << (function_ptr_ms / template_ms) << "x" << std::endl;
    std::cout << "std::function vs 模板: " << (std_function_ms / template_ms) << "x" << std::endl;
}

void test_container_operations() {
    std::cout << "\n=== 容器操作性能对比 ===" << std::endl;
    
    PerformanceTimer timer;
    const int iterations = 1000;
    const int container_size = 10000;
    
    std::vector<int> test_vector(container_size);
    for (int i = 0; i < container_size; ++i) {
        test_vector[i] = i;
    }
    
    // 模板版本
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        template_sum_container(test_vector);
    }
    double template_container_ms = timer.elapsed_ms();
    
    // 运行时版本
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        runtime_sum_vector(test_vector);
    }
    double runtime_container_ms = timer.elapsed_ms();
    
    std::cout << "模板容器操作耗时: " << template_container_ms << " ms" << std::endl;
    std::cout << "运行时容器操作耗时: " << runtime_container_ms << " ms" << std::endl;
    std::cout << "性能比较: " << (runtime_container_ms / template_container_ms) << "x" << std::endl;
}

void test_string_processing() {
    std::cout << "\n=== 字符串处理性能对比 ===" << std::endl;
    
    PerformanceTimer timer;
    const int iterations = 1000000;
    
    // 编译时字符串处理
    CompileTimeString<'H', 'e', 'l', 'l', 'o', ' ', 'W', 'o', 'r', 'l', 'd'> compile_str;
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        volatile size_t result = compile_str.count_char('l');
        (void)result;
    }
    double compile_string_ms = timer.elapsed_ms();
    
    // 运行时字符串处理
    std::string runtime_str = "Hello World";
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        volatile size_t result = runtime_count_char(runtime_str, 'l');
        (void)result;
    }
    double runtime_string_ms = timer.elapsed_ms();
    
    std::cout << "编译时字符串 'l' 计数: " << compile_str.count_char('l') << std::endl;
    std::cout << "运行时字符串 'l' 计数: " << runtime_count_char(runtime_str, 'l') << std::endl;
    std::cout << "编译时字符串处理耗时: " << compile_string_ms << " ms" << std::endl;
    std::cout << "运行时字符串处理耗时: " << runtime_string_ms << " ms" << std::endl;
    std::cout << "性能提升: " << (runtime_string_ms / compile_string_ms) << "x" << std::endl;
}

int main() {
    std::cout << "=== C++ 模板性能测试 ===" << std::endl;
    std::cout << "注意：这些测试结果可能因编译器优化而有所不同" << std::endl;
    
    test_compile_time_vs_runtime();
    test_function_call_performance();
    test_container_operations();
    test_string_processing();
    
    std::cout << "\n=== 性能测试总结 ===" << std::endl;
    std::cout << "1. 编译时计算通常比运行时计算更快" << std::endl;
    std::cout << "2. 模板内联函数通常比函数指针和std::function更快" << std::endl;
    std::cout << "3. 模板容器操作可以被编译器更好地优化" << std::endl;
    std::cout << "4. 编译时字符串处理避免了运行时开销" << std::endl;
    
    return 0;
}