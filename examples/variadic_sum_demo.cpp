#include <iostream>
#include <type_traits>

// ============================================================================
// 可变参数模板（Variadic Templates）详解与求和实现
// ============================================================================

namespace variadic_sum_demo {

// 方法1: 递归实现（C++11/14兼容）
// 递归终止函数 - 处理单个参数的情况
template<typename T>
constexpr T sum_recursive(T value) {
    return value;
}

// 递归展开函数 - 处理多个参数的情况
template<typename T, typename... Rest>
constexpr T sum_recursive(T first, Rest... rest) {
    return first + sum_recursive(rest...);
}

// 方法2: 使用初始化列表展开（C++11/14兼容）
template<typename... Args>
auto sum_initializer_list(Args... args) -> typename std::common_type<Args...>::type {
    using CommonType = typename std::common_type<Args...>::type;
    CommonType result{};
    // 使用初始化列表的副作用来展开参数包
    auto dummy = {(result += static_cast<CommonType>(args), 0)...};
    (void)dummy; // 避免未使用变量警告
    return result;
}

// 方法3: 使用辅助函数和递归（更清晰的实现）
namespace detail {
    // 递归终止条件
    template<typename T>
    constexpr T sum_impl() {
        return T{};
    }
    
    // 递归实现
    template<typename T, typename First, typename... Rest>
    constexpr T sum_impl(First first, Rest... rest) {
        return static_cast<T>(first) + sum_impl<T>(rest...);
    }
}

template<typename... Args>
constexpr auto sum_helper(Args... args) -> typename std::common_type<Args...>::type {
    using CommonType = typename std::common_type<Args...>::type;
    return detail::sum_impl<CommonType>(args...);
}

// 方法4: C++17 折叠表达式（如果支持C++17）
#if __cplusplus >= 201703L
template<typename... Args>
constexpr auto sum_fold(Args... args) {
    return (... + args); // 一元左折叠
    // 等价于: return (((arg1 + arg2) + arg3) + ... + argN);
}

template<typename... Args>
constexpr auto sum_fold_right(Args... args) {
    return (args + ...); // 一元右折叠
    // 等价于: return (arg1 + (arg2 + (arg3 + ... + argN)));
}

template<typename... Args>
constexpr auto sum_fold_with_init(Args... args) {
    return (0 + ... + args); // 二元左折叠，初始值为0
}
#endif

// C++14兼容的conjunction实现
template<typename...>
struct conjunction : std::true_type {};

template<typename B1>
struct conjunction<B1> : B1 {};

template<typename B1, typename... Bn>
struct conjunction<B1, Bn...> : std::conditional<
    static_cast<bool>(B1::value), 
    conjunction<Bn...>, 
    B1
>::type {};

// 高级版本：带类型检查的求和
template<typename... Args>
typename std::enable_if<
    conjunction<std::is_arithmetic<Args>...>::value,
    typename std::common_type<Args...>::type
>::type
sum_arithmetic_only(Args... args) {
    static_assert(sizeof...(args) > 0, "至少需要一个参数");
    return sum_recursive(args...);
}

// 演示函数
void demonstrate_variadic_sum() {
    std::cout << "=== 可变参数模板求和演示 ===" << std::endl;
    
    std::cout << "\n1. 递归实现:" << std::endl;
    std::cout << "   sum_recursive() = " << sum_recursive(0) << std::endl;
    std::cout << "   sum_recursive(1) = " << sum_recursive(1) << std::endl;
    std::cout << "   sum_recursive(1, 2, 3) = " << sum_recursive(1, 2, 3) << std::endl;
    std::cout << "   sum_recursive(1, 2, 3, 4, 5) = " << sum_recursive(1, 2, 3, 4, 5) << std::endl;
    std::cout << "   sum_recursive(1.1, 2.2, 3.3) = " << sum_recursive(1.1, 2.2, 3.3) << std::endl;
    
    std::cout << "\n2. 初始化列表实现:" << std::endl;
    std::cout << "   sum_initializer_list(1, 2, 3) = " << sum_initializer_list(1, 2, 3) << std::endl;
    std::cout << "   sum_initializer_list(1, 2, 3, 4, 5) = " << sum_initializer_list(1, 2, 3, 4, 5) << std::endl;
    std::cout << "   sum_initializer_list(1.5, 2.5, 3.0) = " << sum_initializer_list(1.5, 2.5, 3.0) << std::endl;
    
    std::cout << "\n3. 辅助函数实现:" << std::endl;
    std::cout << "   sum_helper(1, 2, 3) = " << sum_helper(1, 2, 3) << std::endl;
    std::cout << "   sum_helper(1, 2, 3, 4, 5) = " << sum_helper(1, 2, 3, 4, 5) << std::endl;
    std::cout << "   sum_helper(10, 20, 30) = " << sum_helper(10, 20, 30) << std::endl;
    
#if __cplusplus >= 201703L
    std::cout << "\n4. C++17 折叠表达式:" << std::endl;
    std::cout << "   sum_fold(1, 2, 3) = " << sum_fold(1, 2, 3) << std::endl;
    std::cout << "   sum_fold_right(1, 2, 3) = " << sum_fold_right(1, 2, 3) << std::endl;
    std::cout << "   sum_fold_with_init(1, 2, 3) = " << sum_fold_with_init(1, 2, 3) << std::endl;
#else
    std::cout << "\n4. C++17 折叠表达式: 当前编译器不支持C++17" << std::endl;
#endif
    
    std::cout << "\n5. 带类型检查的求和:" << std::endl;
    std::cout << "   sum_arithmetic_only(1, 2, 3) = " << sum_arithmetic_only(1, 2, 3) << std::endl;
    std::cout << "   sum_arithmetic_only(1.0, 2.0, 3.0) = " << sum_arithmetic_only(1.0, 2.0, 3.0) << std::endl;
}

// 展示参数包的其他用法
template<typename... Args>
void show_parameter_pack_info(Args... args) {
    std::cout << "\n=== 参数包信息 ===" << std::endl;
    std::cout << "参数个数: " << sizeof...(Args) << std::endl;
    std::cout << "参数个数 (值): " << sizeof...(args) << std::endl;
    
    // 打印每个参数的类型和值
    std::cout << "参数详情: ";
    auto print_arg = [](const auto& arg) {
        std::cout << "[" << typeid(arg).name() << ":" << arg << "] ";
    };
    
    // 使用初始化列表展开
    auto dummy = {(print_arg(args), 0)...};
    (void)dummy;
    std::cout << std::endl;
}

} // namespace variadic_sum_demo

int main() {
    std::cout << "C++ 可变参数模板求和详解" << std::endl;
    std::cout << "=========================" << std::endl;
    
    variadic_sum_demo::demonstrate_variadic_sum();
    
    std::cout << "\n" << std::endl;
    variadic_sum_demo::show_parameter_pack_info(1, 2.5, "hello", 'c', true);
    
    return 0;
}