#pragma once

#include <iostream>
#include <tuple>
#include <type_traits>
#include <string>
#include <vector>
#include <functional>

namespace variadic_templates {

// 1. 基础变参模板

// 简单的变参函数模板
template<typename... Args>
void print_args(Args... args) {
    // C++14 兼容的参数包展开
    int dummy[] = {0, (std::cout << args << " ", 0)...};
    (void)dummy; // 避免未使用变量警告
    std::cout << std::endl;
}

// 递归变参模板
template<typename T>
T sum_recursive(T value) {
    return value;
}

template<typename T, typename... Args>
T sum_recursive(T first, Args... rest) {
    return first + sum_recursive(rest...);
}

// 2. 参数包大小计算
template<typename... Args>
constexpr size_t count_args(Args...) {
    return sizeof...(Args);
}

// 3. 类型操作

// 获取第一个类型
template<typename T, typename... Args>
struct first_type {
    using type = T;
};

template<typename... Args>
using first_type_t = typename first_type<Args...>::type;

// 获取最后一个类型
template<typename... Args>
struct last_type;

template<typename T>
struct last_type<T> {
    using type = T;
};

template<typename T, typename... Args>
struct last_type<T, Args...> {
    using type = typename last_type<Args...>::type;
};

template<typename... Args>
using last_type_t = typename last_type<Args...>::type;

// 4. 类型检查

// 检查所有类型是否相同
template<typename T, typename... Args>
struct all_same : std::true_type {};

template<typename T, typename U, typename... Args>
struct all_same<T, U, Args...> : std::conditional<
    std::is_same<T, U>::value,
    all_same<T, Args...>,
    std::false_type
>::type {};

template<typename... Args>
constexpr bool all_same_v = all_same<Args...>::value;

// 检查是否包含特定类型
template<typename Target, typename... Args>
struct contains_type : std::false_type {};

template<typename Target, typename T, typename... Args>
struct contains_type<Target, T, Args...> : std::conditional<
    std::is_same<Target, T>::value,
    std::true_type,
    contains_type<Target, Args...>
>::type {};

template<typename Target, typename... Args>
constexpr bool contains_type_v = contains_type<Target, Args...>::value;

// 5. 变参类模板

// 简单的变参类
template<typename... Types>
class VariadicClass {
public:
    static constexpr size_t size = sizeof...(Types);
    
    void print_info() {
        std::cout << "VariadicClass with " << size << " types" << std::endl;
    }
};

// 类型列表
template<typename... Types>
struct TypeList {
    static constexpr size_t size = sizeof...(Types);
};

// 6. 索引访问

// 获取指定索引的类型
template<size_t Index, typename... Types>
struct type_at;

template<size_t Index, typename T, typename... Types>
struct type_at<Index, T, Types...> {
    using type = typename type_at<Index - 1, Types...>::type;
};

template<typename T, typename... Types>
struct type_at<0, T, Types...> {
    using type = T;
};

template<size_t Index, typename... Types>
using type_at_t = typename type_at<Index, Types...>::type;

// 7. 函数对象的变参应用

// 对每个参数应用函数
template<typename Func, typename... Args>
void apply_to_each(Func func, Args... args) {
    int dummy[] = {0, (func(args), 0)...};
    (void)dummy;
}

// 8. 完美转发与变参模板

template<typename Func, typename... Args>
auto call_function(Func&& func, Args&&... args) 
    -> decltype(func(std::forward<Args>(args)...)) {
    return func(std::forward<Args>(args)...);
}

// 9. 变参模板与SFINAE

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

// 只有当所有参数都是算术类型时才启用
template<typename... Args>
typename std::enable_if<
    conjunction<std::is_arithmetic<Args>...>::value, 
    double
>::type
calculate_average(Args... args) {
    static_assert(sizeof...(args) > 0, "At least one argument required");
    return static_cast<double>(sum_recursive(args...)) / sizeof...(args);
}

// 10. 变参模板构造器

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
    
    template<size_t Index>
    auto get() const -> decltype(std::get<Index>(data)) {
        return std::get<Index>(data);
    }
    
    static constexpr size_t size() {
        return sizeof...(Args);
    }
};

// 11. 变参模板的递归处理

// 查找最大值
template<typename T>
constexpr T max_value(T value) {
    return value;
}

template<typename T, typename... Args>
constexpr T max_value(T first, Args... rest) {
    T max_rest = max_value(rest...);
    return (first > max_rest) ? first : max_rest;
}

// 12. 类型转换链

template<typename Target, typename... Sources>
struct can_convert_all : std::true_type {};

template<typename Target, typename Source, typename... Sources>
struct can_convert_all<Target, Source, Sources...> : std::conditional<
    std::is_convertible<Source, Target>::value,
    can_convert_all<Target, Sources...>,
    std::false_type
>::type {};

template<typename Target, typename... Sources>
constexpr bool can_convert_all_v = can_convert_all<Target, Sources...>::value;

// 13. 变参模板工厂函数

template<typename T, typename... Args>
T make_object(Args&&... args) {
    return T(std::forward<Args>(args)...);
}

// 14. 参数包的条件处理

template<typename Predicate, typename... Args>
size_t count_matching(Predicate pred, Args... args) {
    size_t count = 0;
    int dummy[] = {0, (pred(args) ? ++count : count, 0)...};
    (void)dummy;
    return count;
}

// 15. 变参模板与继承

template<typename... Bases>
class MultipleInheritance : public Bases... {
public:
    template<typename... Args>
    MultipleInheritance(Args&&... args) : Bases(std::forward<Args>(args))... {}
};

// 16. 编译时字符串连接（简化版）

template<char... Chars>
struct compile_time_string {
    static constexpr char value[] = {Chars..., '\0'};
    static constexpr size_t length = sizeof...(Chars);
};

template<char... Chars>
constexpr char compile_time_string<Chars...>::value[];

// 17. 变参模板的索引序列

template<size_t... Indices>
struct index_sequence {};

template<size_t N, size_t... Indices>
struct make_index_sequence : make_index_sequence<N-1, N-1, Indices...> {};

template<size_t... Indices>
struct make_index_sequence<0, Indices...> {
    using type = index_sequence<Indices...>;
};

template<size_t N>
using make_index_sequence_t = typename make_index_sequence<N>::type;

// 演示函数声明
void demonstrate_basic_variadic();
void demonstrate_type_operations();
void demonstrate_variadic_classes();
void demonstrate_perfect_forwarding();
void demonstrate_sfinae_with_variadic();
void demonstrate_advanced_techniques();

} // namespace variadic_templates