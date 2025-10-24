#pragma once

#include <iostream>
#include <type_traits>
#include <iterator>
#include <vector>
#include <string>
#include <algorithm>

namespace concepts_examples {

// C++20 概念的 C++14 兼容实现
// 使用 SFINAE 和类型特征来模拟概念

// 1. 基础概念模拟

// 整数概念
template<typename T>
struct Integral {
    static constexpr bool value = std::is_integral<T>::value;
};

template<typename T>
constexpr bool Integral_v = Integral<T>::value;

// 浮点数概念
template<typename T>
struct FloatingPoint {
    static constexpr bool value = std::is_floating_point<T>::value;
};

template<typename T>
constexpr bool FloatingPoint_v = FloatingPoint<T>::value;

// 算术类型概念
template<typename T>
struct Arithmetic {
    static constexpr bool value = std::is_arithmetic<T>::value;
};

template<typename T>
constexpr bool Arithmetic_v = Arithmetic<T>::value;

// 2. 复合概念

// 可比较概念
template<typename T>
class Comparable {
private:
    template<typename U>
    static auto test(int) -> decltype(
        std::declval<U>() == std::declval<U>(),
        std::declval<U>() != std::declval<U>(),
        std::declval<U>() < std::declval<U>(),
        std::declval<U>() > std::declval<U>(),
        std::declval<U>() <= std::declval<U>(),
        std::declval<U>() >= std::declval<U>(),
        std::true_type{}
    );
    
    template<typename>
    static std::false_type test(...);

public:
    static constexpr bool value = decltype(test<T>(0))::value;
};

template<typename T>
constexpr bool Comparable_v = Comparable<T>::value;

// 可打印概念
template<typename T>
class Printable {
private:
    template<typename U>
    static auto test(int) -> decltype(
        std::declval<std::ostream&>() << std::declval<U>(),
        std::true_type{}
    );
    
    template<typename>
    static std::false_type test(...);

public:
    static constexpr bool value = decltype(test<T>(0))::value;
};

template<typename T>
constexpr bool Printable_v = Printable<T>::value;

// 3. 容器概念

// 迭代器概念
template<typename T>
class Iterator {
private:
    template<typename U>
    static auto test(int) -> decltype(
        ++std::declval<U&>(),
        *std::declval<U>(),
        std::declval<U>() == std::declval<U>(),
        std::declval<U>() != std::declval<U>(),
        std::true_type{}
    );
    
    template<typename>
    static std::false_type test(...);

public:
    static constexpr bool value = decltype(test<T>(0))::value;
};

template<typename T>
constexpr bool Iterator_v = Iterator<T>::value;

// 容器概念
template<typename T>
class Container {
private:
    template<typename U>
    static auto test(int) -> decltype(
        std::declval<U>().begin(),
        std::declval<U>().end(),
        std::declval<U>().size(),
        std::declval<U>().empty(),
        std::true_type{}
    );
    
    template<typename>
    static std::false_type test(...);

public:
    static constexpr bool value = decltype(test<T>(0))::value;
};

template<typename T>
constexpr bool Container_v = Container<T>::value;

// 4. 函数概念

// 可调用概念
template<typename F, typename... Args>
class Callable {
private:
    template<typename Func, typename... Arguments>
    static auto test(int) -> decltype(
        std::declval<Func>()(std::declval<Arguments>()...),
        std::true_type{}
    );
    
    template<typename, typename...>
    static std::false_type test(...);

public:
    static constexpr bool value = decltype(test<F, Args...>(0))::value;
};

template<typename F, typename... Args>
constexpr bool Callable_v = Callable<F, Args...>::value;

// 谓词概念
template<typename F, typename T>
class Predicate {
private:
    template<typename Func, typename Arg>
    static auto test(int) -> decltype(
        static_cast<bool>(std::declval<Func>()(std::declval<Arg>())),
        std::true_type{}
    );
    
    template<typename, typename>
    static std::false_type test(...);

public:
    static constexpr bool value = decltype(test<F, T>(0))::value;
};

template<typename F, typename T>
constexpr bool Predicate_v = Predicate<F, T>::value;

// 5. 使用概念的函数模板

// 只接受整数类型的函数
template<typename T>
typename std::enable_if<Integral_v<T>, T>::type
increment(T value) {
    return value + 1;
}

// 只接受可比较类型的函数
template<typename T>
typename std::enable_if<Comparable_v<T>, T>::type
get_max(const T& a, const T& b) {
    return (a > b) ? a : b;
}

// 只接受可打印类型的函数
template<typename T>
typename std::enable_if<Printable_v<T>, void>::type
print_value(const T& value) {
    std::cout << "Value: " << value << std::endl;
}

// 只接受容器类型的函数
template<typename Container>
typename std::enable_if<Container_v<Container>, void>::type
print_container_info(const Container& container) {
    std::cout << "Container size: " << container.size() 
              << ", empty: " << (container.empty() ? "yes" : "no") << std::endl;
}

// 6. 复杂概念组合

// 可排序概念（可比较 + 容器）
template<typename Container>
struct Sortable {
    using value_type = typename Container::value_type;
    static constexpr bool value = Container_v<Container> && 
                                 Comparable_v<value_type>;
};

template<typename Container>
constexpr bool Sortable_v = Sortable<Container>::value;

// 使用复合概念的函数
template<typename Container>
typename std::enable_if<Sortable_v<Container>, void>::type
sort_container(Container& container) {
    std::sort(container.begin(), container.end());
    std::cout << "Container sorted successfully" << std::endl;
}

// 7. 高级概念示例

// 支持算术运算的概念
template<typename T>
class ArithmeticOperations {
private:
    template<typename U>
    static auto test(int) -> decltype(
        std::declval<U>() + std::declval<U>(),
        std::declval<U>() - std::declval<U>(),
        std::declval<U>() * std::declval<U>(),
        std::declval<U>() / std::declval<U>(),
        std::true_type{}
    );
    
    template<typename>
    static std::false_type test(...);

public:
    static constexpr bool value = decltype(test<T>(0))::value;
};

template<typename T>
constexpr bool ArithmeticOperations_v = ArithmeticOperations<T>::value;

// 数值类型概念（算术类型 + 支持算术运算）
template<typename T>
struct Numeric {
    static constexpr bool value = Arithmetic_v<T> && ArithmeticOperations_v<T>;
};

template<typename T>
constexpr bool Numeric_v = Numeric<T>::value;

// 使用数值概念的函数
template<typename T>
typename std::enable_if<Numeric_v<T>, T>::type
calculate_average(const std::vector<T>& values) {
    if (values.empty()) {
        return T{};
    }
    
    T sum = T{};
    for (const auto& value : values) {
        sum += value;
    }
    return sum / static_cast<T>(values.size());
}

// 8. 概念检查辅助函数

template<typename T>
void check_concept_compliance() {
    std::cout << "Type: " << typeid(T).name() << std::endl;
    std::cout << "  Integral: " << (Integral_v<T> ? "Yes" : "No") << std::endl;
    std::cout << "  FloatingPoint: " << (FloatingPoint_v<T> ? "Yes" : "No") << std::endl;
    std::cout << "  Arithmetic: " << (Arithmetic_v<T> ? "Yes" : "No") << std::endl;
    std::cout << "  Comparable: " << (Comparable_v<T> ? "Yes" : "No") << std::endl;
    std::cout << "  Printable: " << (Printable_v<T> ? "Yes" : "No") << std::endl;
    std::cout << "  ArithmeticOperations: " << (ArithmeticOperations_v<T> ? "Yes" : "No") << std::endl;
    std::cout << "  Numeric: " << (Numeric_v<T> ? "Yes" : "No") << std::endl;
    std::cout << std::endl;
}

// 演示函数声明
void demonstrate_basic_concepts();
void demonstrate_container_concepts();
void demonstrate_function_concepts();
void demonstrate_concept_combinations();
void demonstrate_concept_checking();

} // namespace concepts_examples