/**
 * 函数模板测试文件
 * 测试function_templates.h中的各种功能
 */

#include "../include/function_templates.h"
#include <iostream>
#include <vector>
#include <string>
#include <cassert>

// 使用命名空间
using namespace function_templates;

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

// 测试基础函数模板
void test_basic_templates() {
    std::cout << "\n=== 测试基础函数模板 ===" << std::endl;
    
    // 测试max_value
    TestFramework::assert_test(
        max_value(10, 20) == 20,
        "max_value整数比较"
    );
    
    TestFramework::assert_test(
        max_value(3.14, 2.71) == 3.14,
        "max_value浮点数比较"
    );
    
    TestFramework::assert_test(
        max_value('a', 'z') == 'z',
        "max_value字符比较"
    );
}

// 测试多参数模板
void test_multi_parameter_templates() {
    std::cout << "\n=== 测试多参数模板 ===" << std::endl;
    
    // 测试add函数
    TestFramework::assert_test(
        add(10, 3.14) == 13.14,
        "add混合类型加法"
    );
    
    TestFramework::assert_test(
        add(1.5, 2) == 3.5,
        "add浮点数和整数"
    );
}

// 测试可变参数模板
void test_variadic_templates() {
    std::cout << "\n=== 测试可变参数模板 ===" << std::endl;
    
    // 测试sum函数
    TestFramework::assert_test(
        sum(1, 2, 3, 4, 5) == 15,
        "sum多个整数求和"
    );
    
    TestFramework::assert_test(
        sum(1.1, 2.2, 3.3) == 6.6,
        "sum浮点数求和"
    );
    
    // 测试print_args (无返回值，只测试编译)
    std::cout << "测试print_args: ";
    print_args(1, 2, 3, 4);
    TestFramework::assert_test(true, "print_args函数调用");
}

// 测试容器操作模板
void test_container_operations() {
    std::cout << "\n=== 测试容器操作模板 ===" << std::endl;
    
    std::vector<int> numbers = {1, 2, 3, 4, 5};
    
    // 测试print_container
    std::cout << "测试print_container: ";
    print_container(numbers);
    TestFramework::assert_test(true, "print_container函数调用");
    
    std::string text = "Hello";
    std::cout << "测试print_container字符串: ";
    print_container(text);
    TestFramework::assert_test(true, "print_container字符串调用");
}

// 测试谓词函数模板
void test_predicate_templates() {
    std::cout << "\n=== 测试谓词函数模板 ===" << std::endl;
    
    std::vector<int> numbers = {1, 2, 3, 4, 5, 6};
    
    // 测试count_if_custom
    auto is_even = [](int x) { return x % 2 == 0; };
    TestFramework::assert_test(
        count_if_custom(numbers, is_even) == 3,
        "count_if_custom计数偶数"
    );
    
    auto is_greater_than_3 = [](int x) { return x > 3; };
    TestFramework::assert_test(
        count_if_custom(numbers, is_greater_than_3) == 3,
        "count_if_custom计数大于3的数"
    );
}

// 测试类型推导
void test_type_deduction() {
    std::cout << "\n=== 测试类型推导 ===" << std::endl;
    
    // 测试make_unique_ptr
    auto ptr1 = make_unique_ptr(42);
    TestFramework::assert_test(
        *ptr1 == 42,
        "make_unique_ptr创建整数指针"
    );
    
    auto ptr2 = make_unique_ptr(std::string("Hello"));
    TestFramework::assert_test(
        *ptr2 == "Hello",
        "make_unique_ptr创建字符串指针"
    );
}

// 测试递归模板
void test_recursive_templates() {
    std::cout << "\n=== 测试递归模板 ===" << std::endl;
    
    // 测试power函数
    TestFramework::assert_test(
        power(2, 3) == 8,
        "power计算2的3次方"
    );
    
    TestFramework::assert_test(
        power(5, 0) == 1,
        "power计算5的0次方"
    );
    
    TestFramework::assert_test(
        power(3, 4) == 81,
        "power计算3的4次方"
    );
}

int main() {
    std::cout << "=== 函数模板功能测试 ===" << std::endl;
    
    test_basic_templates();
    test_multi_parameter_templates();
    test_variadic_templates();
    test_container_operations();
    test_predicate_templates();
    test_type_deduction();
    test_recursive_templates();
    
    TestFramework::print_summary();
    
    return 0;
}