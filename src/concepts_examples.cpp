#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <type_traits>

// 简化的概念演示实现，不依赖头文件
namespace concepts_examples {

// 基础概念检查
template<typename T>
void check_integral() {
    std::cout << "Type " << typeid(T).name() << " is integral: " 
              << std::is_integral<T>::value << std::endl;
}

template<typename T>
void check_arithmetic() {
    std::cout << "Type " << typeid(T).name() << " is arithmetic: " 
              << std::is_arithmetic<T>::value << std::endl;
}

// 容器概念检查
template<typename T>
class has_size {
private:
    template<typename U>
    static auto test(int) -> decltype(std::declval<U>().size(), std::true_type{});
    template<typename>
    static std::false_type test(...);
public:
    static constexpr bool value = decltype(test<T>(0))::value;
};

template<typename T>
void check_container() {
    std::cout << "Type " << typeid(T).name() << " has size(): " 
              << has_size<T>::value << std::endl;
}

void demonstrate_basic_concepts() {
    std::cout << "\n=== 基础概念演示 ===" << std::endl;
    
    check_integral<int>();
    check_integral<double>();
    check_integral<char>();
    
    std::cout << std::endl;
    
    check_arithmetic<int>();
    check_arithmetic<double>();
    check_arithmetic<std::string>();
}

void demonstrate_container_concepts() {
    std::cout << "\n=== 容器概念演示 ===" << std::endl;
    
    check_container<std::vector<int>>();
    check_container<std::string>();
    check_container<int>();
}

void demonstrate_function_concepts() {
    std::cout << "\n=== 函数概念演示 ===" << std::endl;
    
    // 简单的函数概念演示
    auto lambda = [](int x) { return x * 2; };
    std::cout << "Lambda function result: " << lambda(5) << std::endl;
    
    // 谓词概念演示
    auto is_even = [](int x) { return x % 2 == 0; };
    std::vector<int> numbers = {1, 2, 3, 4, 5, 6};
    
    auto count = std::count_if(numbers.begin(), numbers.end(), is_even);
    std::cout << "Even numbers count: " << count << std::endl;
}

void demonstrate_concept_combinations() {
    std::cout << "\n=== 概念组合演示 ===" << std::endl;
    
    // 演示类型组合检查
    std::cout << "int is integral and arithmetic: " 
              << (std::is_integral<int>::value && std::is_arithmetic<int>::value) 
              << std::endl;
    
    std::cout << "double is not integral but arithmetic: " 
              << (!std::is_integral<double>::value && std::is_arithmetic<double>::value) 
              << std::endl;
}

void demonstrate_concept_checking() {
    std::cout << "\n=== 概念检查演示 ===" << std::endl;
    
    // 类型特征检查
    std::cout << "Type checking results:" << std::endl;
    std::cout << "  int: integral=" << std::is_integral<int>::value 
              << ", floating=" << std::is_floating_point<int>::value << std::endl;
    std::cout << "  double: integral=" << std::is_integral<double>::value 
              << ", floating=" << std::is_floating_point<double>::value << std::endl;
    std::cout << "  string: integral=" << std::is_integral<std::string>::value 
              << ", floating=" << std::is_floating_point<std::string>::value << std::endl;
}

void run_all_demonstrations() {
    std::cout << "C++ 概念演示程序" << std::endl;
    std::cout << "================" << std::endl;
    
    demonstrate_basic_concepts();
    demonstrate_container_concepts();
    demonstrate_function_concepts();
    demonstrate_concept_combinations();
    demonstrate_concept_checking();
}

} // namespace concepts_examples

int main() {
    concepts_examples::run_all_demonstrations();
    return 0;
}