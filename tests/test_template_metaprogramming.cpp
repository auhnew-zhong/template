/**
 * 模板元编程测试文件
 * 测试template_metaprogramming.h中的各种功能
 */

#include "../include/template_metaprogramming.h"
#include <iostream>
#include <vector>
#include <string>
#include <cassert>

// 使用命名空间
using namespace template_metaprogramming;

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

// 测试SFINAE功能
void test_sfinae() {
    std::cout << "\n=== 测试SFINAE功能 ===" << std::endl;
    
    // 测试has_size
    TestFramework::assert_test(
        has_size<std::vector<int>>::value == true,
        "has_size检测std::vector"
    );
    
    TestFramework::assert_test(
        has_size<int>::value == false,
        "has_size检测int类型"
    );
    
    TestFramework::assert_test(
        has_size<std::string>::value == true,
        "has_size检测std::string"
    );
}

// 测试std::enable_if功能
void test_enable_if() {
    std::cout << "\n=== 测试std::enable_if功能 ===" << std::endl;
    
    // 测试safe_subtract
    TestFramework::assert_test(
        safe_subtract(10, 5) == 5,
        "safe_subtract正常减法"
    );
    
    TestFramework::assert_test(
        safe_subtract(3, 8) == 0,
        "safe_subtract避免负数"
    );
}

// 测试类型特征
void test_type_traits() {
    std::cout << "\n=== 测试类型特征 ===" << std::endl;
    
    // 测试is_string
    TestFramework::assert_test(
        is_string<std::string>::value == true,
        "is_string检测std::string"
    );
    
    TestFramework::assert_test(
        is_string<int>::value == false,
        "is_string检测非字符串类型"
    );
    
    // 测试all_integral
    TestFramework::assert_test(
        all_integral<int, char, short>::value == true,
        "all_integral检测全整数类型"
    );
    
    TestFramework::assert_test(
        all_integral<int, double, char>::value == false,
        "all_integral检测混合类型"
    );
}

// 测试类型选择器
void test_type_selector() {
    std::cout << "\n=== 测试类型选择器 ===" << std::endl;
    
    // 测试conditional
    using selected_type1 = typename conditional<true, int, double>::type;
    TestFramework::assert_test(
        std::is_same<selected_type1, int>::value == true,
        "conditional选择第一个类型"
    );
    
    using selected_type2 = typename conditional<false, int, double>::type;
    TestFramework::assert_test(
        std::is_same<selected_type2, double>::value == true,
        "conditional选择第二个类型"
    );
}

// 测试编译时计算
void test_compile_time_calculation() {
    std::cout << "\n=== 测试编译时计算 ===" << std::endl;
    
    // 测试factorial
    TestFramework::assert_test(
        factorial<5>::value == 120,
        "factorial<5>计算"
    );
    
    TestFramework::assert_test(
        factorial<0>::value == 1,
        "factorial<0>边界情况"
    );
    
    TestFramework::assert_test(
        factorial<1>::value == 1,
        "factorial<1>边界情况"
    );
}

// 测试成员函数检测
void test_member_function_detection() {
    std::cout << "\n=== 测试成员函数检测 ===" << std::endl;
    
    // 创建测试类
    struct TestClass {
        void test_method() {}
    };
    
    struct NoMethodClass {
        int data;
    };
    
    // 测试has_member_function
    TestFramework::assert_test(
        has_member_function<TestClass, void()>::value == true,
        "has_member_function检测存在的方法"
    );
    
    TestFramework::assert_test(
        has_member_function<NoMethodClass, void()>::value == false,
        "has_member_function检测不存在的方法"
    );
}

// 测试get_size_modern函数
void test_get_size_modern() {
    std::cout << "\n=== 测试get_size_modern函数 ===" << std::endl;
    
    std::vector<int> vec = {1, 2, 3, 4, 5};
    TestFramework::assert_test(
        get_size_modern(vec) == 5,
        "get_size_modern检测vector大小"
    );
    
    std::string str = "Hello";
    TestFramework::assert_test(
        get_size_modern(str) == 5,
        "get_size_modern检测string大小"
    );
}

int main() {
    std::cout << "=== 模板元编程功能测试 ===" << std::endl;
    
    test_sfinae();
    test_enable_if();
    test_type_traits();
    test_type_selector();
    test_compile_time_calculation();
    test_member_function_detection();
    test_get_size_modern();
    
    TestFramework::print_summary();
    
    return 0;
}