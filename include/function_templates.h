#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <type_traits>
#include <functional>
#include <memory>
#include <chrono>
#include <limits>

namespace function_templates {

// 1. 基础函数模板
template<typename T>
T max_value(const T& a, const T& b) {
    return (a > b) ? a : b;
}

// 2. 多参数函数模板
template<typename T, typename U>
auto add(const T& a, const U& b) -> decltype(a + b) {
    return a + b;
}

// 3. 变参模板函数
template<typename T>
T sum(T value) {
    return value;
}

template<typename T, typename... Args>
T sum(T first, Args... args) {
    return first + sum(args...);
}

// 4. 完美转发示例
template<typename T>
void process_value(T&& value) {
    // 使用完美转发保持值类别
    forward_to_impl(std::forward<T>(value));
}

template<typename T>
void forward_to_impl(T&& value) {
    std::cout << "Processing: " << value << std::endl;
}

// 5. SFINAE 函数重载
template<typename T>
typename std::enable_if<std::is_integral<T>::value, void>::type
print_type_info(const T& value) {
    std::cout << "Integer value: " << value << std::endl;
}

template<typename T>
typename std::enable_if<std::is_floating_point<T>::value, void>::type
print_type_info(const T& value) {
    std::cout << "Floating point value: " << value << std::endl;
}

template<typename T>
typename std::enable_if<!std::is_arithmetic<T>::value, void>::type
print_type_info(const T& value) {
    std::cout << "Non-arithmetic value: " << value << std::endl;
}

// 6. 函数模板特化
template<typename T>
void specialized_function(const T& value) {
    std::cout << "Generic version: " << value << std::endl;
}

// 特化版本
template<>
void specialized_function<std::string>(const std::string& value) {
    std::cout << "String specialization: \"" << value << "\"" << std::endl;
}

// 7. 容器操作函数模板
template<typename Container>
void print_container(const Container& container) {
    std::cout << "Container contents: ";
    for (const auto& item : container) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

// 8. 谓词函数模板
template<typename Container, typename Predicate>
auto count_if_custom(const Container& container, Predicate pred) 
    -> decltype(container.size()) {
    decltype(container.size()) count = 0;
    for (const auto& item : container) {
        if (pred(item)) {
            ++count;
        }
    }
    return count;
}

// 9. 类型推导辅助函数
template<typename T>
auto make_unique_ptr(T&& value) -> std::unique_ptr<typename std::decay<T>::type> {
    using DecayedType = typename std::decay<T>::type;
    return std::unique_ptr<DecayedType>(new DecayedType(std::forward<T>(value)));
}

// 10. 函数对象包装器
template<typename Func, typename... Args>
auto call_with_timing(Func&& func, Args&&... args) 
    -> decltype(func(std::forward<Args>(args)...)) {
    auto start = std::chrono::high_resolution_clock::now();
    auto result = func(std::forward<Args>(args)...);
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "Function execution time: " << duration.count() << " microseconds" << std::endl;
    
    return result;
}

// 11. 递归函数模板
template<typename T>
constexpr T power(T base, int exp) {
    return (exp == 0) ? 1 : base * power(base, exp - 1);
}

// 12. 条件编译函数模板
template<typename T>
typename std::enable_if<std::is_same<T, int>::value, T>::type
safe_divide(T a, T b) {
    return (b != 0) ? a / b : 0;
}

template<typename T>
typename std::enable_if<std::is_floating_point<T>::value, T>::type
safe_divide(T a, T b) {
    return (b != T{0}) ? a / b : std::numeric_limits<T>::quiet_NaN();
}

// 13. 高阶函数模板
template<typename Container, typename UnaryFunction>
auto transform_container(const Container& input, UnaryFunction func) 
    -> std::vector<decltype(func(*input.begin()))> {
    using ResultType = decltype(func(*input.begin()));
    std::vector<ResultType> result;
    result.reserve(input.size());
    
    for (const auto& item : input) {
        result.push_back(func(item));
    }
    return result;
}

// 14. 模板参数包展开
template<typename... Args>
void print_args(Args... args) {
    // C++17 折叠表达式的C++14替代方案
    int dummy[] = {0, (std::cout << args << " ", 0)...};
    (void)dummy; // 避免未使用变量警告
    std::cout << std::endl;
}

// 15. 函数模板的返回类型推导
template<typename T, typename U>
auto multiply(T a, U b) -> decltype(a * b) {
    return a * b;
}

// 16. 模板函数的重载决议
template<typename T>
void overloaded_function(T value) {
    std::cout << "Template version: " << value << std::endl;
}

void overloaded_function(int value) {
    std::cout << "Non-template version for int: " << value << std::endl;
}

// 17. 函数模板与lambda结合
template<typename Container, typename Predicate>
auto find_first_matching(const Container& container, Predicate pred) 
    -> decltype(container.begin()) {
    return std::find_if(container.begin(), container.end(), pred);
}

// 18. 编译时计算函数模板
template<int N>
constexpr int fibonacci() {
    return (N <= 1) ? N : fibonacci<N-1>() + fibonacci<N-2>();
}

// 特化以避免深度递归
template<>
constexpr int fibonacci<0>() { return 0; }

template<>
constexpr int fibonacci<1>() { return 1; }

// 演示函数声明
void demonstrate_basic_templates();
void demonstrate_variadic_templates();
void demonstrate_perfect_forwarding();
void demonstrate_sfinae_overloading();
void demonstrate_template_specialization();
void demonstrate_advanced_techniques();

} // namespace function_templates