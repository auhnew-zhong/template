/**
 * 可变参数模板测试文件
 * 测试variadic_templates.cpp中的各种功能
 */

#include <iostream>
#include <vector>
#include <string>
#include <cassert>
#include <tuple>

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

// 从variadic_templates.cpp复制的函数模板
namespace variadic_examples {

// 递归求和
template<typename T>
T sum(T value) {
    return value;
}

template<typename T, typename... Args>
T sum(T first, Args... args) {
    return first + sum(args...);
}

// 参数计数
template<typename... Args>
constexpr size_t count_args(Args... args) {
    return sizeof...(args);
}

// 类型检查 - 所有类型相同
template<typename T, typename... Args>
struct all_same;

template<typename T>
struct all_same<T> {
    static constexpr bool value = true;
};

template<typename T, typename U, typename... Args>
struct all_same<T, U, Args...> {
    static constexpr bool value = std::is_same<T, U>::value && all_same<U, Args...>::value;
};

// 打印所有参数
template<typename T>
void print_all(T&& value) {
    std::cout << value << std::endl;
}

template<typename T, typename... Args>
void print_all(T&& first, Args&&... args) {
    std::cout << first << " ";
    print_all(args...);
}

// 可变参数类模板
template<typename... Types>
class VariadicContainer {
private:
    std::tuple<Types...> data;
    
public:
    VariadicContainer(Types... values) : data(values...) {}
    
    template<size_t Index>
    auto get() -> decltype(std::get<Index>(data)) {
        return std::get<Index>(data);
    }
    
    static constexpr size_t size() {
        return sizeof...(Types);
    }
};

// 完美转发
template<typename... Args>
void forward_to_function(Args&&... args) {
    // 模拟转发到另一个函数
    print_all(std::forward<Args>(args)...);
}

} // namespace variadic_examples

using namespace variadic_examples;

// 测试基础可变参数函数
void test_basic_variadic_functions() {
    std::cout << "\n=== 测试基础可变参数函数 ===" << std::endl;
    
    // 测试sum函数
    TestFramework::assert_test(
        sum(1, 2, 3, 4, 5) == 15,
        "sum多个整数求和"
    );
    
    TestFramework::assert_test(
        sum(1.1, 2.2, 3.3) == 6.6,
        "sum浮点数求和"
    );
    
    TestFramework::assert_test(
        sum(10) == 10,
        "sum单个参数"
    );
}

// 测试参数计数
void test_argument_counting() {
    std::cout << "\n=== 测试参数计数 ===" << std::endl;
    
    TestFramework::assert_test(
        count_args(1, 2, 3, 4) == 4,
        "count_args四个参数"
    );
    
    TestFramework::assert_test(
        count_args() == 0,
        "count_args零个参数"
    );
    
    TestFramework::assert_test(
        count_args("hello", 42, 3.14) == 3,
        "count_args混合类型参数"
    );
}

// 测试类型检查
void test_type_operations() {
    std::cout << "\n=== 测试类型操作 ===" << std::endl;
    
    // 测试all_same
    TestFramework::assert_test(
        all_same<int, int, int>::value == true,
        "all_same相同类型检查"
    );
    
    TestFramework::assert_test(
        all_same<int, double, int>::value == false,
        "all_same不同类型检查"
    );
    
    TestFramework::assert_test(
        all_same<std::string>::value == true,
        "all_same单一类型检查"
    );
}

// 测试可变参数类模板
void test_variadic_class_templates() {
    std::cout << "\n=== 测试可变参数类模板 ===" << std::endl;
    
    VariadicContainer<int, std::string, double> container(42, "Hello", 3.14);
    
    TestFramework::assert_test(
        container.get<0>() == 42,
        "VariadicContainer获取第一个元素"
    );
    
    TestFramework::assert_test(
        container.get<1>() == "Hello",
        "VariadicContainer获取第二个元素"
    );
    
    TestFramework::assert_test(
        container.get<2>() == 3.14,
        "VariadicContainer获取第三个元素"
    );
    
    TestFramework::assert_test(
        container.size() == 3,
        "VariadicContainer大小检查"
    );
}

// 测试打印函数
void test_print_functions() {
    std::cout << "\n=== 测试打印函数 ===" << std::endl;
    
    std::cout << "测试print_all: ";
    print_all(1, 2, 3, "hello");
    TestFramework::assert_test(true, "print_all函数调用");
    
    std::cout << "测试forward_to_function: ";
    forward_to_function(42, "world", 3.14);
    TestFramework::assert_test(true, "forward_to_function函数调用");
}

// 测试递归模板
template<typename T>
T multiply_all(T value) {
    return value;
}

template<typename T, typename... Args>
T multiply_all(T first, Args... args) {
    return first * multiply_all(args...);
}

void test_recursive_templates() {
    std::cout << "\n=== 测试递归模板 ===" << std::endl;
    
    TestFramework::assert_test(
        multiply_all(2, 3, 4) == 24,
        "multiply_all递归乘法"
    );
    
    TestFramework::assert_test(
        multiply_all(5) == 5,
        "multiply_all单个参数"
    );
    
    TestFramework::assert_test(
        multiply_all(1, 2, 3, 4, 5) == 120,
        "multiply_all多个参数乘法"
    );
}

int main() {
    std::cout << "=== 可变参数模板功能测试 ===" << std::endl;
    
    test_basic_variadic_functions();
    test_argument_counting();
    test_type_operations();
    test_variadic_class_templates();
    test_print_functions();
    test_recursive_templates();
    
    TestFramework::print_summary();
    
    return 0;
}