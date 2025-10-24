/**
 * Concepts示例测试文件
 * 测试concepts_examples.cpp中的各种功能
 */

#include <iostream>
#include <vector>
#include <string>
#include <cassert>

// 简单的测试框架
class TestFramework {
private:
    static int total_tests;
    static int passed_tests;
    
public:
    static void assert_test(bool condition, const std::string& test_name) {
        total_tests++;
        if (condition) {
            passed_tests++;
            std::cout << "[PASS] " << test_name << std::endl;
        } else {
            std::cout << "[FAIL] " << test_name << std::endl;
        }
    }
    
    static void print_summary() {
        std::cout << "\n=== 测试总结 ===" << std::endl;
        std::cout << "总测试数: " << total_tests << std::endl;
        std::cout << "通过测试: " << passed_tests << std::endl;
        std::cout << "失败测试: " << (total_tests - passed_tests) << std::endl;
        std::cout << "通过率: " << (100.0 * passed_tests / total_tests) << "%" << std::endl;
    }
};

int TestFramework::total_tests = 0;
int TestFramework::passed_tests = 0;

// 从concepts_examples.cpp复制的类型特征
template<typename T>
struct has_size {
    template<typename U>
    static auto test(int) -> decltype(std::declval<U>().size(), std::true_type{});
    
    template<typename>
    static std::false_type test(...);
    
    static constexpr bool value = decltype(test<T>(0))::value;
};

// 测试基础类型特征
void test_basic_type_traits() {
    std::cout << "\n=== 测试基础类型特征 ===" << std::endl;
    
    // 测试std::is_integral
    TestFramework::assert_test(
        std::is_integral<int>::value == true,
        "is_integral检测int类型"
    );
    
    TestFramework::assert_test(
        std::is_integral<double>::value == false,
        "is_integral检测double类型"
    );
    
    // 测试std::is_arithmetic
    TestFramework::assert_test(
        std::is_arithmetic<int>::value == true,
        "is_arithmetic检测int类型"
    );
    
    TestFramework::assert_test(
        std::is_arithmetic<std::string>::value == false,
        "is_arithmetic检测string类型"
    );
}

// 测试自定义类型特征
void test_custom_type_traits() {
    std::cout << "\n=== 测试自定义类型特征 ===" << std::endl;
    
    // 测试has_size
    TestFramework::assert_test(
        has_size<std::vector<int>>::value == true,
        "has_size检测vector类型"
    );
    
    TestFramework::assert_test(
        has_size<std::string>::value == true,
        "has_size检测string类型"
    );
    
    TestFramework::assert_test(
        has_size<int>::value == false,
        "has_size检测int类型"
    );
}

// 测试函数模板约束
template<typename T>
typename std::enable_if<std::is_integral<T>::value, T>::type
constrained_add(T a, T b) {
    return a + b;
}

template<typename T>
typename std::enable_if<std::is_floating_point<T>::value, T>::type
constrained_add(T a, T b) {
    return a + b;
}

void test_function_constraints() {
    std::cout << "\n=== 测试函数约束 ===" << std::endl;
    
    // 测试整数约束
    TestFramework::assert_test(
        constrained_add(5, 3) == 8,
        "constrained_add整数加法"
    );
    
    // 测试浮点数约束
    TestFramework::assert_test(
        constrained_add(3.14, 2.86) == 6.0,
        "constrained_add浮点数加法"
    );
}

// 测试容器约束
template<typename Container>
typename std::enable_if<has_size<Container>::value, size_t>::type
get_container_size(const Container& c) {
    return c.size();
}

void test_container_constraints() {
    std::cout << "\n=== 测试容器约束 ===" << std::endl;
    
    std::vector<int> vec = {1, 2, 3, 4, 5};
    TestFramework::assert_test(
        get_container_size(vec) == 5,
        "get_container_size获取vector大小"
    );
    
    std::string str = "Hello";
    TestFramework::assert_test(
        get_container_size(str) == 5,
        "get_container_size获取string大小"
    );
}

// 测试类型组合约束
template<typename T>
struct is_numeric_container {
    static constexpr bool value = has_size<T>::value && 
        std::is_arithmetic<typename T::value_type>::value;
};

template<typename Container>
typename std::enable_if<is_numeric_container<Container>::value, 
    typename Container::value_type>::type
sum_container(const Container& c) {
    typename Container::value_type sum = 0;
    for (const auto& item : c) {
        sum += item;
    }
    return sum;
}

void test_combined_constraints() {
    std::cout << "\n=== 测试组合约束 ===" << std::endl;
    
    std::vector<int> numbers = {1, 2, 3, 4, 5};
    TestFramework::assert_test(
        sum_container(numbers) == 15,
        "sum_container计算整数vector总和"
    );
    
    std::vector<double> doubles = {1.1, 2.2, 3.3};
    TestFramework::assert_test(
        sum_container(doubles) == 6.6,
        "sum_container计算浮点数vector总和"
    );
}

int main() {
    std::cout << "=== Concepts示例功能测试 ===" << std::endl;
    
    test_basic_type_traits();
    test_custom_type_traits();
    test_function_constraints();
    test_container_constraints();
    test_combined_constraints();
    
    TestFramework::print_summary();
    
    return 0;
}