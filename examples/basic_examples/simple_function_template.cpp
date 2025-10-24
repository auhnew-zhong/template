/**
 * 简单函数模板示例
 * 演示基本的模板语法和使用方法
 */

#include <iostream>
#include <string>
#include <vector>

// 1. 基础函数模板
template<typename T>
T max_value(T a, T b) {
    return (a > b) ? a : b;
}

// 2. 多参数模板
template<typename T, typename U>
auto add(T a, U b) -> decltype(a + b) {
    return a + b;
}

// 3. 带默认参数的模板
template<typename T = int>
T square(T value) {
    return value * value;
}

// 4. 非类型模板参数
template<int N>
int factorial() {
    return N * factorial<N-1>();
}

// 特化：终止递归
template<>
int factorial<0>() {
    return 1;
}

template<>
int factorial<1>() {
    return 1;
}

// 5. 容器操作模板
template<typename Container>
void print_container(const Container& container) {
    std::cout << "容器内容: ";
    for (const auto& item : container) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

int main() {
    std::cout << "=== 简单函数模板示例 ===" << std::endl;
    
    // 测试基础函数模板
    std::cout << "\n1. 基础函数模板测试:" << std::endl;
    std::cout << "max_value(10, 20) = " << max_value(10, 20) << std::endl;
    std::cout << "max_value(3.14, 2.71) = " << max_value(3.14, 2.71) << std::endl;
    std::cout << "max_value('a', 'z') = " << max_value('a', 'z') << std::endl;
    
    // 测试多参数模板
    std::cout << "\n2. 多参数模板测试:" << std::endl;
    std::cout << "add(10, 3.14) = " << add(10, 3.14) << std::endl;
    std::cout << "add(1.5, 2) = " << add(1.5, 2) << std::endl;
    
    // 测试默认参数模板
    std::cout << "\n3. 默认参数模板测试:" << std::endl;
    std::cout << "square(5) = " << square(5) << std::endl;
    std::cout << "square(3.14) = " << square(3.14) << std::endl;
    
    // 测试非类型模板参数
    std::cout << "\n4. 非类型模板参数测试:" << std::endl;
    std::cout << "factorial<5>() = " << factorial<5>() << std::endl;
    std::cout << "factorial<0>() = " << factorial<0>() << std::endl;
    
    // 测试容器操作模板
    std::cout << "\n5. 容器操作模板测试:" << std::endl;
    std::vector<int> numbers = {1, 2, 3, 4, 5};
    print_container(numbers);
    
    std::vector<std::string> words = {"Hello", "Template", "World"};
    print_container(words);
    
    return 0;
}