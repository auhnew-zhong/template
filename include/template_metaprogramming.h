#pragma once

#include <iostream>
#include <type_traits>
#include <string>
#include <vector>
#include <array>

namespace template_metaprogramming {

// 1. SFINAE 类型检测示例

// 检测类型是否有 size() 方法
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

// 检测类型是否有 begin() 和 end() 方法
template<typename T>
class has_begin_end {
private:
    template<typename U>
    static auto test_begin(int) -> decltype(std::declval<U>().begin(), std::true_type{});
    template<typename>
    static std::false_type test_begin(...);
    
    template<typename U>
    static auto test_end(int) -> decltype(std::declval<U>().end(), std::true_type{});
    template<typename>
    static std::false_type test_end(...);

public:
    static constexpr bool value = decltype(test_begin<T>(0))::value && 
                                 decltype(test_end<T>(0))::value;
};

// 2. std::enable_if 函数重载示例

// 为有 size() 方法的类型获取大小
template<typename T>
typename std::enable_if<has_size<T>::value, size_t>::type
get_size(const T& container) {
    return container.size();
}

// 为数组类型获取大小
template<typename T, size_t N>
constexpr size_t get_size(const T(&)[N]) {
    return N;
}

// 3. constexpr if 示例 (需要C++17，这里提供C++14兼容版本)
template<typename T>
constexpr size_t get_size_modern(const T& obj) {
    return has_size<T>::value ? obj.size() : 
           (std::is_array<T>::value ? std::extent<T>::value : 1);
}

// 4. 自定义类型特征

// 检测是否为字符串类型
template<typename T>
struct is_string : std::false_type {};

template<>
struct is_string<std::string> : std::true_type {};

template<>
struct is_string<const char*> : std::true_type {};

template<size_t N>
struct is_string<char[N]> : std::true_type {};

template<size_t N>
struct is_string<const char[N]> : std::true_type {};

// 便利的变量模板
template<typename T>
constexpr bool is_string_v = is_string<T>::value;

// 5. 复杂的 SFINAE 示例：安全的减法操作
template<typename T>
typename std::enable_if<std::is_unsigned<T>::value, T>::type
safe_subtract(T a, T b) {
    return (a >= b) ? (a - b) : T{0};
}

template<typename T>
typename std::enable_if<std::is_signed<T>::value, T>::type
safe_subtract(T a, T b) {
    return a - b; // 有符号类型可以直接减法
}

// 6. 类型选择器
template<bool Condition, typename TrueType, typename FalseType>
struct conditional {
    using type = TrueType;
};

template<typename TrueType, typename FalseType>
struct conditional<false, TrueType, FalseType> {
    using type = FalseType;
};

template<bool Condition, typename TrueType, typename FalseType>
using conditional_t = typename conditional<Condition, TrueType, FalseType>::type;

// 7. 递归模板示例：编译时阶乘
template<int N>
struct factorial {
    static constexpr int value = N * factorial<N-1>::value;
};

template<>
struct factorial<0> {
    static constexpr int value = 1;
};

template<int N>
constexpr int factorial_v = factorial<N>::value;

// 8. 变参模板与 SFINAE 结合
template<typename... Args>
struct all_integral : std::true_type {};

template<typename T, typename... Args>
struct all_integral<T, Args...> : std::conditional_t<
    std::is_integral<T>::value,
    all_integral<Args...>,
    std::false_type
> {};

template<typename... Args>
constexpr bool all_integral_v = all_integral<Args...>::value;

// 只有当所有参数都是整数类型时才启用的函数
template<typename... Args>
typename std::enable_if<all_integral_v<Args...>, int>::type
sum_integers(Args... args) {
    // C++14兼容的递归实现，替代C++17折叠表达式
    return sum_integers_impl(args...);
}

// 递归实现的辅助函数
template<typename T>
constexpr T sum_integers_impl(T value) {
    return value;
}

template<typename T, typename... Args>
constexpr T sum_integers_impl(T first, Args... rest) {
    return first + sum_integers_impl(rest...);
}

// 9. 成员函数检测
template<typename T>
class has_clear {
private:
    template<typename U>
    static auto test(int) -> decltype(std::declval<U>().clear(), std::true_type{});
    
    template<typename>
    static std::false_type test(...);

public:
    static constexpr bool value = decltype(test<T>(0))::value;
};

template<typename T>
constexpr bool has_clear_v = has_clear<T>::value;

// 条件性清空容器
template<typename T>
typename std::enable_if<has_clear_v<T>>::type
clear_if_possible(T& container) {
    container.clear();
}

template<typename T>
typename std::enable_if<!has_clear_v<T>>::type
clear_if_possible(T&) {
    // 对于没有 clear() 方法的类型，什么都不做
}

// 10. 高级 SFINAE：检测特定签名的成员函数
template<typename T, typename Signature>
struct has_member_function;

template<typename T, typename R, typename... Args>
struct has_member_function<T, R(Args...)> {
private:
    template<typename U>
    static auto test(int) -> decltype(
        std::declval<U>().template operator()<Args...>(),
        std::is_same<R, decltype(std::declval<U>().template operator()<Args...>())>::value,
        std::true_type{}
    );
    
    template<typename>
    static std::false_type test(...);

public:
    static constexpr bool value = decltype(test<T>(0))::value;
};

// 演示函数声明
void demonstrate_sfinae();
void demonstrate_enable_if();
void demonstrate_type_traits();
void demonstrate_conditional_compilation();

} // namespace template_metaprogramming