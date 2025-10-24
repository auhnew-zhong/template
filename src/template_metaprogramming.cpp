#include "../include/template_metaprogramming.h"
#include <vector>
#include <list>
#include <array>
#include <string>

namespace template_metaprogramming {

void demonstrate_sfinae() {
    std::cout << "\n=== SFINAE 演示 ===" << std::endl;
    
    // 测试 has_size
    std::cout << "has_size 测试:" << std::endl;
    std::cout << "  std::vector<int>: " << has_size<std::vector<int>>::value << std::endl;
    std::cout << "  std::string: " << has_size<std::string>::value << std::endl;
    std::cout << "  int: " << has_size<int>::value << std::endl;
    
    // 测试 has_begin_end
    std::cout << "\nhas_begin_end 测试:" << std::endl;
    std::cout << "  std::vector<int>: " << has_begin_end<std::vector<int>>::value << std::endl;
    std::cout << "  std::list<int>: " << has_begin_end<std::list<int>>::value << std::endl;
    std::cout << "  int: " << has_begin_end<int>::value << std::endl;
    
    // 测试 get_size 函数
    std::cout << "\nget_size 函数测试:" << std::endl;
    std::vector<int> vec = {1, 2, 3, 4, 5};
    std::cout << "  vector size: " << get_size(vec) << std::endl;
    
    int arr[] = {1, 2, 3};
    std::cout << "  array size: " << get_size(arr) << std::endl;
    
    std::string str = "hello";
    std::cout << "  string size: " << get_size(str) << std::endl;
}

void demonstrate_enable_if() {
    std::cout << "\n=== std::enable_if 演示 ===" << std::endl;
    
    // 测试 safe_subtract
    std::cout << "safe_subtract 测试:" << std::endl;
    
    // 无符号类型
    unsigned int ua = 10, ub = 15;
    std::cout << "  unsigned: " << ua << " - " << ub << " = " << safe_subtract(ua, ub) << std::endl;
    
    ua = 15; ub = 10;
    std::cout << "  unsigned: " << ua << " - " << ub << " = " << safe_subtract(ua, ub) << std::endl;
    
    // 有符号类型
    int sa = 10, sb = 15;
    std::cout << "  signed: " << sa << " - " << sb << " = " << safe_subtract(sa, sb) << std::endl;
    
    // 测试 sum_integers
    std::cout << "\nsum_integers 测试:" << std::endl;
    std::cout << "  sum(1, 2, 3, 4, 5) = " << sum_integers(1, 2, 3, 4, 5) << std::endl;
    
    // 测试 clear_if_possible
    std::cout << "\nclear_if_possible 测试:" << std::endl;
    std::vector<int> test_vec = {1, 2, 3};
    std::cout << "  vector size before clear: " << test_vec.size() << std::endl;
    clear_if_possible(test_vec);
    std::cout << "  vector size after clear: " << test_vec.size() << std::endl;
    
    int test_int = 42;
    std::cout << "  int value before clear: " << test_int << std::endl;
    clear_if_possible(test_int);
    std::cout << "  int value after clear: " << test_int << std::endl;
}

void demonstrate_type_traits() {
    std::cout << "\n=== 类型特征演示 ===" << std::endl;
    
    // 测试 is_string
    std::cout << "is_string 测试:" << std::endl;
    std::cout << "  std::string: " << is_string<std::string>::value << std::endl;
    std::cout << "  const char*: " << is_string<const char*>::value << std::endl;
    std::cout << "  char[10]: " << is_string<char[10]>::value << std::endl;
    std::cout << "  int: " << is_string<int>::value << std::endl;
    
    // 测试 conditional
    std::cout << "\nconditional 测试:" << std::endl;
    using type1 = conditional_t<true, int, double>;
    using type2 = conditional_t<false, int, double>;
    std::cout << "  conditional_t<true, int, double> is int: " 
              << std::is_same<type1, int>::value << std::endl;
    std::cout << "  conditional_t<false, int, double> is double: " 
              << std::is_same<type2, double>::value << std::endl;
    
    // 测试编译时阶乘
    std::cout << "\n编译时阶乘测试:" << std::endl;
    std::cout << "  factorial<0> = " << factorial_v<0> << std::endl;
    std::cout << "  factorial<1> = " << factorial_v<1> << std::endl;
    std::cout << "  factorial<5> = " << factorial_v<5> << std::endl;
    std::cout << "  factorial<10> = " << factorial_v<10> << std::endl;
}

void demonstrate_conditional_compilation() {
    std::cout << "\n=== 条件编译演示 ===" << std::endl;
    
    // 测试 all_integral
    std::cout << "all_integral 测试:" << std::endl;
    std::cout << "  all_integral<int, long, short>: " 
              << all_integral_v<int, long, short> << std::endl;
    std::cout << "  all_integral<int, double, short>: " 
              << all_integral_v<int, double, short> << std::endl;
    std::cout << "  all_integral<>: " << all_integral_v<> << std::endl;
    
    // 测试现代化的 get_size_modern
    std::cout << "\nget_size_modern 测试:" << std::endl;
    std::vector<int> modern_vec = {1, 2, 3, 4};
    std::cout << "  vector size: " << get_size_modern(modern_vec) << std::endl;
    
    // 注意：get_size_modern对数组和基本类型的处理需要特殊实现
    // 这里只演示容器类型
    std::string modern_str = "hello world";
    std::cout << "  string size: " << get_size_modern(modern_str) << std::endl;
}

// 辅助函数用于演示
template<typename T>
void print_type_info() {
    std::cout << "Type: " << typeid(T).name() << std::endl;
    std::cout << "  has_size: " << has_size<T>::value << std::endl;
    std::cout << "  has_begin_end: " << has_begin_end<T>::value << std::endl;
    std::cout << "  has_clear: " << has_clear_v<T> << std::endl;
    std::cout << "  is_string: " << is_string_v<T> << std::endl;
}

void run_all_demonstrations() {
    std::cout << "C++ 模板元编程演示程序" << std::endl;
    std::cout << "========================" << std::endl;
    
    demonstrate_sfinae();
    demonstrate_enable_if();
    demonstrate_type_traits();
    demonstrate_conditional_compilation();
    
    std::cout << "\n=== 类型信息总结 ===" << std::endl;
    print_type_info<std::vector<int>>();
    std::cout << std::endl;
    print_type_info<std::string>();
    std::cout << std::endl;
    print_type_info<int>();
    std::cout << std::endl;
    print_type_info<double>();
}

} // namespace template_metaprogramming

// 主函数用于测试
int main() {
    template_metaprogramming::run_all_demonstrations();
    return 0;
}