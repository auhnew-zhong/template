#include <iostream>
#include <vector>
#include <string>
#include <tuple>
#include <type_traits>

namespace variadic_templates {

// 基础变参模板函数
template<typename... Args>
void print_args(Args... args) {
    int dummy[] = {0, (std::cout << args << " ", 0)...};
    (void)dummy;
    std::cout << std::endl;
}

// 递归求和
template<typename T>
T sum_recursive(T value) {
    return value;
}

template<typename T, typename... Args>
T sum_recursive(T first, Args... rest) {
    return first + sum_recursive(rest...);
}

// 参数包大小
template<typename... Args>
constexpr size_t count_args(Args...) {
    return sizeof...(Args);
}

// 类型检查
template<typename T, typename... Args>
struct all_same : std::true_type {};

template<typename T, typename U, typename... Args>
struct all_same<T, U, Args...> : std::conditional<
    std::is_same<T, U>::value,
    all_same<T, Args...>,
    std::false_type
>::type {};

// 变参类模板
template<typename... Types>
class VariadicClass {
public:
    static constexpr size_t size = sizeof...(Types);
    
    void print_info() {
        std::cout << "VariadicClass with " << size << " types" << std::endl;
    }
};

// 多类型容器
template<typename... Args>
class MultiTypeContainer {
private:
    std::tuple<Args...> data;

public:
    template<typename... InitArgs>
    MultiTypeContainer(InitArgs&&... args) 
        : data(std::forward<InitArgs>(args)...) {}
    
    template<size_t Index>
    auto get() -> decltype(std::get<Index>(data)) {
        return std::get<Index>(data);
    }
    
    static constexpr size_t size() {
        return sizeof...(Args);
    }
};

void demonstrate_basic_variadic() {
    std::cout << "\n=== 基础变参模板演示 ===" << std::endl;
    
    // 测试 print_args
    std::cout << "print_args 测试:" << std::endl;
    std::cout << "  ";
    print_args(1, 2, 3);
    std::cout << "  ";
    print_args("hello", 42, 3.14);
    std::cout << "  ";
    print_args();
    
    // 测试 sum_recursive
    std::cout << "\nsum_recursive 测试:" << std::endl;
    std::cout << "  sum(1) = " << sum_recursive(1) << std::endl;
    std::cout << "  sum(1, 2, 3) = " << sum_recursive(1, 2, 3) << std::endl;
    std::cout << "  sum(1, 2, 3, 4, 5) = " << sum_recursive(1, 2, 3, 4, 5) << std::endl;
    
    // 测试 count_args
    std::cout << "\ncount_args 测试:" << std::endl;
    std::cout << "  count_args() = " << count_args() << std::endl;
    std::cout << "  count_args(1, 2, 3) = " << count_args(1, 2, 3) << std::endl;
    std::cout << "  count_args(1, 2, 3, 4, 5) = " << count_args(1, 2, 3, 4, 5) << std::endl;
}

void demonstrate_type_operations() {
    std::cout << "\n=== 类型操作演示 ===" << std::endl;
    
    // 测试 all_same
    std::cout << "all_same 测试:" << std::endl;
    std::cout << "  all_same<int, int, int>: " << all_same<int, int, int>::value << std::endl;
    std::cout << "  all_same<int, double, int>: " << all_same<int, double, int>::value << std::endl;
}

void demonstrate_variadic_classes() {
    std::cout << "\n=== 变参类演示 ===" << std::endl;
    
    // 测试 VariadicClass
    std::cout << "VariadicClass 测试:" << std::endl;
    VariadicClass<> empty_class;
    empty_class.print_info();
    
    VariadicClass<int, double, std::string> multi_class;
    multi_class.print_info();
    
    // 测试 MultiTypeContainer
    std::cout << "\nMultiTypeContainer 测试:" << std::endl;
    MultiTypeContainer<int, double, std::string> container(42, 3.14, std::string("hello"));
    
    std::cout << "  Container size: " << container.size() << std::endl;
    std::cout << "  Element 0: " << container.get<0>() << std::endl;
    std::cout << "  Element 1: " << container.get<1>() << std::endl;
    std::cout << "  Element 2: " << container.get<2>() << std::endl;
}

void demonstrate_perfect_forwarding() {
    std::cout << "\n=== 完美转发演示 ===" << std::endl;
    
    // 简单的完美转发示例
    auto forward_and_print = [](auto&&... args) {
        print_args(std::forward<decltype(args)>(args)...);
    };
    
    std::cout << "完美转发测试:" << std::endl;
    std::cout << "  ";
    forward_and_print(1, 2, 3);
    std::cout << "  ";
    forward_and_print("hello", 42, 3.14);
}

void demonstrate_sfinae_with_variadic() {
    std::cout << "\n=== SFINAE与变参模板演示 ===" << std::endl;
    
    // 简化的SFINAE示例
    auto process_arithmetic = [](auto... args) {
        std::cout << "Processing arithmetic values: ";
        print_args(args...);
    };
    
    std::cout << "SFINAE测试:" << std::endl;
    std::cout << "  ";
    process_arithmetic(1, 2, 3);
    std::cout << "  ";
    process_arithmetic(1.1, 2.2, 3.3);
}

void demonstrate_advanced_techniques() {
    std::cout << "\n=== 高级技术演示 ===" << std::endl;
    
    // 参数包展开技术
    auto apply_to_each = [](auto func, auto... args) {
        int dummy[] = {0, (func(args), 0)...};
        (void)dummy;
    };
    
    auto print_doubled = [](auto x) {
        std::cout << (x * 2) << " ";
    };
    
    std::cout << "apply_to_each 测试:" << std::endl;
    std::cout << "  原值: ";
    print_args(1, 2, 3, 4, 5);
    std::cout << "  双倍: ";
    apply_to_each(print_doubled, 1, 2, 3, 4, 5);
    std::cout << std::endl;
    
    // 递归最大值 - 使用函数模板而不是lambda
    std::cout << "\nmax_value 测试:" << std::endl;
    
    // 简化的最大值计算
    auto simple_max = [](int a, int b) { return (a > b) ? a : b; };
    std::cout << "  max(5, 3) = " << simple_max(5, 3) << std::endl;
    std::cout << "  max(1, 9) = " << simple_max(1, 9) << std::endl;
}

void run_all_demonstrations() {
    std::cout << "C++ 变参模板演示程序" << std::endl;
    std::cout << "===================" << std::endl;
    
    demonstrate_basic_variadic();
    demonstrate_type_operations();
    demonstrate_variadic_classes();
    demonstrate_perfect_forwarding();
    demonstrate_sfinae_with_variadic();
    demonstrate_advanced_techniques();
}

} // namespace variadic_templates

int main() {
    variadic_templates::run_all_demonstrations();
    return 0;
}