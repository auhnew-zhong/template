#include "../include/function_templates.h"
#include <vector>
#include <string>
#include <chrono>
#include <limits>
#include <iostream>

namespace function_templates {

void demonstrate_basic_templates() {
    std::cout << "\n=== 基础函数模板演示 ===" << std::endl;
    
    // 测试 max_value
    std::cout << "max_value 测试:" << std::endl;
    std::cout << "  max_value(10, 20) = " << max_value(10, 20) << std::endl;
    std::cout << "  max_value(3.14, 2.71) = " << max_value(3.14, 2.71) << std::endl;
    std::cout << "  max_value('a', 'z') = " << max_value('a', 'z') << std::endl;
    
    // 测试 add
    std::cout << "\nadd 测试:" << std::endl;
    std::cout << "  add(10, 20) = " << add(10, 20) << std::endl;
    std::cout << "  add(3.14, 2) = " << add(3.14, 2) << std::endl;
    std::cout << "  add(1.5f, 2.5) = " << add(1.5f, 2.5) << std::endl;
    
    // 测试 multiply
    std::cout << "\nmultiply 测试:" << std::endl;
    std::cout << "  multiply(5, 6) = " << multiply(5, 6) << std::endl;
    std::cout << "  multiply(2.5, 4) = " << multiply(2.5, 4) << std::endl;
}

void demonstrate_variadic_templates() {
    std::cout << "\n=== 变参模板演示 ===" << std::endl;
    
    // 测试 sum
    std::cout << "sum 测试:" << std::endl;
    std::cout << "  sum(1) = " << sum(1) << std::endl;
    std::cout << "  sum(1, 2, 3) = " << sum(1, 2, 3) << std::endl;
    std::cout << "  sum(1, 2, 3, 4, 5) = " << sum(1, 2, 3, 4, 5) << std::endl;
    std::cout << "  sum(1.1, 2.2, 3.3) = " << sum(1.1, 2.2, 3.3) << std::endl;
    
    // 测试 print_args
    std::cout << "\nprint_args 测试:" << std::endl;
    std::cout << "  print_args(1, 2, 3): ";
    print_args(1, 2, 3);
    std::cout << "  print_args(\"hello\", 42, 3.14): ";
    print_args("hello", 42, 3.14);
    
    // 测试 power
    std::cout << "\npower 测试:" << std::endl;
    std::cout << "  power(2, 3) = " << power(2, 3) << std::endl;
    std::cout << "  power(3, 4) = " << power(3, 4) << std::endl;
    std::cout << "  power(1.5, 2) = " << power(1.5, 2) << std::endl;
}

void demonstrate_perfect_forwarding() {
    std::cout << "\n=== 完美转发演示 ===" << std::endl;
    
    // 测试 process_value
    std::cout << "process_value 测试:" << std::endl;
    int value = 42;
    process_value(value);           // 左值
    process_value(100);             // 右值
    process_value(std::string("hello")); // 临时对象
    
    // 测试 make_unique_ptr
    std::cout << "\nmake_unique_ptr 测试:" << std::endl;
    auto ptr1 = make_unique_ptr(42);
    auto ptr2 = make_unique_ptr(std::string("hello"));
    std::cout << "  ptr1 value: " << *ptr1 << std::endl;
    std::cout << "  ptr2 value: " << *ptr2 << std::endl;
}

void demonstrate_sfinae_overloading() {
    std::cout << "\n=== SFINAE 重载演示 ===" << std::endl;
    
    // 测试 print_type_info
    std::cout << "print_type_info 测试:" << std::endl;
    print_type_info(42);
    print_type_info(3.14);
    print_type_info(std::string("hello"));
    
    // 测试 safe_divide
    std::cout << "\nsafe_divide 测试:" << std::endl;
    std::cout << "  safe_divide(10, 3) = " << safe_divide(10, 3) << std::endl;
    std::cout << "  safe_divide(10, 0) = " << safe_divide(10, 0) << std::endl;
    std::cout << "  safe_divide(10.0, 3.0) = " << safe_divide(10.0, 3.0) << std::endl;
    std::cout << "  safe_divide(10.0, 0.0) = " << safe_divide(10.0, 0.0) << std::endl;
}

void demonstrate_template_specialization() {
    std::cout << "\n=== 模板特化演示 ===" << std::endl;
    
    // 测试 specialized_function
    std::cout << "specialized_function 测试:" << std::endl;
    specialized_function(42);
    specialized_function(3.14);
    specialized_function(std::string("hello world"));
    
    // 测试 overloaded_function
    std::cout << "\noverloaded_function 测试:" << std::endl;
    overloaded_function(42);        // 调用非模板版本
    overloaded_function(3.14);      // 调用模板版本
    overloaded_function('A');       // 调用模板版本
}

void demonstrate_advanced_techniques() {
    std::cout << "\n=== 高级技术演示 ===" << std::endl;
    
    // 测试容器操作
    std::cout << "容器操作测试:" << std::endl;
    std::vector<int> vec = {1, 2, 3, 4, 5};
    print_container(vec);
    
    std::vector<std::string> str_vec = {"hello", "world", "template"};
    print_container(str_vec);
    
    // 测试 count_if_custom
    std::cout << "\ncount_if_custom 测试:" << std::endl;
    auto is_even = [](int x) { return x % 2 == 0; };
    auto count = count_if_custom(vec, is_even);
    std::cout << "  偶数个数: " << count << std::endl;
    
    auto is_long = [](const std::string& s) { return s.length() > 5; };
    auto long_count = count_if_custom(str_vec, is_long);
    std::cout << "  长字符串个数: " << long_count << std::endl;
    
    // 测试 transform_container
    std::cout << "\ntransform_container 测试:" << std::endl;
    auto square = [](int x) { return x * x; };
    auto squared = transform_container(vec, square);
    std::cout << "  原始: ";
    print_container(vec);
    std::cout << "  平方: ";
    print_container(squared);
    
    // 测试 find_first_matching
    std::cout << "\nfind_first_matching 测试:" << std::endl;
    auto greater_than_3 = [](int x) { return x > 3; };
    auto it = find_first_matching(vec, greater_than_3);
    if (it != vec.end()) {
        std::cout << "  第一个大于3的元素: " << *it << std::endl;
    }
    
    // 测试编译时计算
    std::cout << "\n编译时计算测试:" << std::endl;
    std::cout << "  fibonacci<0> = " << fibonacci<0>() << std::endl;
    std::cout << "  fibonacci<1> = " << fibonacci<1>() << std::endl;
    std::cout << "  fibonacci<5> = " << fibonacci<5>() << std::endl;
    std::cout << "  fibonacci<10> = " << fibonacci<10>() << std::endl;
}

// 辅助函数用于计时测试
template<typename Func>
void time_function(const std::string& name, Func func) {
    auto start = std::chrono::high_resolution_clock::now();
    func();
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << name << " 执行时间: " << duration.count() << " 微秒" << std::endl;
}

void run_all_demonstrations() {
    std::cout << "C++ 函数模板演示程序" << std::endl;
    std::cout << "====================" << std::endl;
    
    time_function("基础模板", demonstrate_basic_templates);
    time_function("变参模板", demonstrate_variadic_templates);
    time_function("完美转发", demonstrate_perfect_forwarding);
    time_function("SFINAE重载", demonstrate_sfinae_overloading);
    time_function("模板特化", demonstrate_template_specialization);
    time_function("高级技术", demonstrate_advanced_techniques);
}

} // namespace function_templates

// 主函数用于测试
int main() {
    function_templates::run_all_demonstrations();
    return 0;
}