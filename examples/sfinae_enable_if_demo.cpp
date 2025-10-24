/**
 * @file sfinae_enable_if_demo.cpp
 * @brief SFINAE 与 std::enable_if 详细示例演示
 * 
 * 本文件演示了 SFINAE (Substitution Failure Is Not An Error) 技术
 * 和 std::enable_if 的各种使用方法，包括：
 * - 基础 SFINAE 概念
 * - std::enable_if 的不同使用模式
 * - 类型检测技术
 * - 条件函数重载
 * - 实际应用案例
 * 
 * @author C++ Templates Demo
 * @date 2024
 */

#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <type_traits>
#include <utility>

namespace sfinae_demo {

// ========== 1. 基础 SFINAE 概念演示 ==========

/**
 * @brief 基础 SFINAE 示例：检测类型是否有 size() 方法
 * 
 * 这个例子展示了 SFINAE 的核心原理：
 * - 当模板参数替换失败时，不产生编译错误
 * - 而是从重载候选集中移除该模板
 */
namespace basic_sfinae {
    
    // 版本1：如果 T 有 size() 方法，返回其大小
    template<typename T>
    auto get_size_impl(const T& container, int) -> decltype(container.size()) {
        std::cout << "调用有 size() 方法的版本" << std::endl;
        return container.size();
    }
    
    // 版本2：备用版本，返回固定值
    template<typename T>
    int get_size_impl(const T&, long) {  // 使用不同参数类型降低优先级
        std::cout << "调用备用版本" << std::endl;
        return -1;
    }
    
    // 统一接口
    template<typename T>
    auto get_size(const T& obj) -> decltype(get_size_impl(obj, 0)) {
        return get_size_impl(obj, 0);
    }
    
    void demonstrate() {
        std::cout << "=== 基础 SFINAE 演示 ===" << std::endl;
        
        std::vector<int> vec = {1, 2, 3, 4, 5};
        int number = 42;
        
        std::cout << "vector 的大小: " << get_size(vec) << std::endl;
        std::cout << "int 的大小: " << get_size(number) << std::endl;
        std::cout << std::endl;
    }
}

// ========== 2. std::enable_if 的不同使用模式 ==========

namespace enable_if_patterns {
    
    // 模式1：返回类型 SFINAE
    template<typename T>
    typename std::enable_if<std::is_integral<T>::value, T>::type
    add_integers_v1(T a, T b) {
        std::cout << "使用返回类型 SFINAE 的整数加法" << std::endl;
        return a + b;
    }
    
    // 模式2：模板参数 SFINAE (C++14 风格)
    template<typename T, 
             typename = std::enable_if_t<std::is_floating_point<T>::value>>
    T multiply_floats_v2(T a, T b) {
        std::cout << "使用模板参数 SFINAE 的浮点数乘法" << std::endl;
        return a * b;
    }
    
    // 模式3：函数参数 SFINAE
    template<typename T>
    void process_arithmetic_v3(T value, 
                              std::enable_if_t<std::is_arithmetic<T>::value>* = nullptr) {
        std::cout << "使用函数参数 SFINAE 处理算术类型: " << value << std::endl;
    }
    
    // 模式4：C++17 风格的简化语法
    template<typename T>
    std::enable_if_t<std::is_pointer<T>::value, void>
    process_pointer_v4(T ptr) {
        std::cout << "处理指针类型，值为: " << *ptr << std::endl;
    }
    
    void demonstrate() {
        std::cout << "=== std::enable_if 使用模式演示 ===" << std::endl;
        
        // 测试整数加法
        std::cout << "add_integers_v1(10, 20) = " << add_integers_v1(10, 20) << std::endl;
        
        // 测试浮点数乘法
        std::cout << "multiply_floats_v2(3.14, 2.0) = " << multiply_floats_v2(3.14, 2.0) << std::endl;
        
        // 测试算术类型处理
        process_arithmetic_v3(42);
        process_arithmetic_v3(3.14);
        
        // 测试指针处理
        int value = 100;
        process_pointer_v4(&value);
        
        std::cout << std::endl;
    }
}

// ========== 3. 高级类型检测技术 ==========

namespace type_detection {
    
    // 检测是否有 size() 方法
    template<typename T>
    struct has_size {
    private:
        template<typename U>
        static auto test(int) -> decltype(std::declval<U>().size(), std::true_type{});
        
        template<typename>
        static std::false_type test(...);
        
    public:
        static constexpr bool value = decltype(test<T>(0))::value;
    };
    
    // 检测是否有 begin() 和 end() 方法
    template<typename T>
    struct has_begin_end {
    private:
        template<typename U>
        static auto test(int) -> decltype(
            std::declval<U>().begin(),
            std::declval<U>().end(),
            std::true_type{});
        
        template<typename>
        static std::false_type test(...);
        
    public:
        static constexpr bool value = decltype(test<T>(0))::value;
    };
    
    // 检测是否支持输出流操作
    template<typename T>
    struct is_printable {
    private:
        template<typename U>
        static auto test(int) -> decltype(std::cout << std::declval<U>(), std::true_type{});
        
        template<typename>
        static std::false_type test(...);
        
    public:
        static constexpr bool value = decltype(test<T>(0))::value;
    };
    
    // 检测是否可以进行比较操作
    template<typename T>
    struct is_comparable {
    private:
        template<typename U>
        static auto test(int) -> decltype(
            std::declval<U>() < std::declval<U>(),
            std::declval<U>() == std::declval<U>(),
            std::true_type{});
        
        template<typename>
        static std::false_type test(...);
        
    public:
        static constexpr bool value = decltype(test<T>(0))::value;
    };
    
    void demonstrate() {
        std::cout << "=== 高级类型检测演示 ===" << std::endl;
        
        // 测试各种类型的特征
        std::cout << "std::vector<int> 类型特征:" << std::endl;
        std::cout << "  has_size: " << has_size<std::vector<int>>::value << std::endl;
        std::cout << "  has_begin_end: " << has_begin_end<std::vector<int>>::value << std::endl;
        std::cout << "  is_printable: " << is_printable<std::vector<int>>::value << std::endl;
        std::cout << "  is_comparable: " << is_comparable<std::vector<int>>::value << std::endl;
        
        std::cout << "int 类型特征:" << std::endl;
        std::cout << "  has_size: " << has_size<int>::value << std::endl;
        std::cout << "  has_begin_end: " << has_begin_end<int>::value << std::endl;
        std::cout << "  is_printable: " << is_printable<int>::value << std::endl;
        std::cout << "  is_comparable: " << is_comparable<int>::value << std::endl;
        
        std::cout << "std::string 类型特征:" << std::endl;
        std::cout << "  has_size: " << has_size<std::string>::value << std::endl;
        std::cout << "  has_begin_end: " << has_begin_end<std::string>::value << std::endl;
        std::cout << "  is_printable: " << is_printable<std::string>::value << std::endl;
        std::cout << "  is_comparable: " << is_comparable<std::string>::value << std::endl;
        
        std::cout << std::endl;
    }
}

// ========== 4. 条件函数重载实战 ==========

namespace conditional_overloading {
    
    using namespace type_detection;
    
    // 根据是否有 size() 方法选择不同的实现
    template<typename T>
    std::enable_if_t<has_size<T>::value, size_t>
    get_container_size(const T& container) {
        std::cout << "获取容器实际大小: ";
        return container.size();
    }
    
    template<typename T>
    std::enable_if_t<!has_size<T>::value, size_t>
    get_container_size(const T&) {
        std::cout << "返回默认大小: ";
        return 0;
    }
    
    // 根据是否可迭代选择不同的打印方式
    template<typename T>
    std::enable_if_t<has_begin_end<T>::value, void>
    print_container(const T& container) {
        std::cout << "迭代打印容器: ";
        for (const auto& item : container) {
            std::cout << item << " ";
        }
        std::cout << std::endl;
    }
    
    template<typename T>
    std::enable_if_t<!has_begin_end<T>::value, void>
    print_container(const T& item) {
        std::cout << "直接打印单个值: " << item << std::endl;
    }
    
    // 根据类型选择不同的处理策略
    template<typename T>
    std::enable_if_t<std::is_integral<T>::value, std::string>
    describe_type(T) {
        return "这是一个整数类型";
    }
    
    template<typename T>
    std::enable_if_t<std::is_floating_point<T>::value, std::string>
    describe_type(T) {
        return "这是一个浮点数类型";
    }
    
    template<typename T>
    std::enable_if_t<std::is_same<T, std::string>::value, std::string>
    describe_type(const T&) {
        return "这是一个字符串类型";
    }
    
    void demonstrate() {
        std::cout << "=== 条件函数重载演示 ===" << std::endl;
        
        // 测试容器大小获取
        std::vector<int> vec = {1, 2, 3, 4, 5};
        std::string str = "hello";
        int number = 42;
        
        std::cout << get_container_size(vec) << std::endl;
        std::cout << get_container_size(str) << std::endl;
        std::cout << get_container_size(number) << std::endl;
        
        // 测试容器打印
        print_container(vec);
        print_container(str);
        print_container(number);
        
        // 测试类型描述
        std::cout << "describe_type(42): " << describe_type(42) << std::endl;
        std::cout << "describe_type(3.14): " << describe_type(3.14) << std::endl;
        std::cout << "describe_type(string): " << describe_type(std::string("hello")) << std::endl;
        
        std::cout << std::endl;
    }
}

// ========== 5. 实际应用案例 ==========

namespace practical_examples {
    
    using namespace type_detection;
    
    // 案例1：安全的数值运算
    template<typename T>
    std::enable_if_t<std::is_signed<T>::value, T>
    safe_subtract(T a, T b) {
        std::cout << "有符号数减法: ";
        return a - b;  // 有符号数可以直接减法
    }
    
    template<typename T>
    std::enable_if_t<std::is_unsigned<T>::value, T>
    safe_subtract(T a, T b) {
        std::cout << "无符号数安全减法: ";
        return (a >= b) ? (a - b) : T{0};  // 防止无符号下溢
    }
    
    // 案例2：类型安全的容器操作
    template<typename Container, typename Value>
    std::enable_if_t<has_size<Container>::value, void>
    safe_add_element(Container& container, const Value& value) {
        std::cout << "向容器添加元素: " << value << std::endl;
        container.push_back(value);
    }
    
    template<typename T, typename Value>
    std::enable_if_t<!has_size<T>::value, void>
    safe_add_element(T&, const Value& value) {
        std::cout << "无法向非容器类型添加元素: " << value << std::endl;
    }
    
    // 案例3：通用的查找函数
    template<typename Container, typename Value>
    std::enable_if_t<has_begin_end<Container>::value, bool>
    contains(const Container& container, const Value& value) {
        std::cout << "在容器中查找元素: " << value << " -> ";
        for (const auto& item : container) {
            if (item == value) {
                return true;
            }
        }
        return false;
    }
    
    template<typename T, typename Value>
    std::enable_if_t<!has_begin_end<T>::value, bool>
    contains(const T& item, const Value& value) {
        std::cout << "比较单个值: " << item << " == " << value << " -> ";
        return item == value;
    }
    
    // 案例4：智能打印函数
    template<typename T>
    std::enable_if_t<has_begin_end<T>::value && !std::is_same<T, std::string>::value, void>
    smart_print(const T& container) {
        std::cout << "容器内容: [";
        bool first = true;
        for (const auto& item : container) {
            if (!first) std::cout << ", ";
            std::cout << item;
            first = false;
        }
        std::cout << "]" << std::endl;
    }
    
    template<typename T>
    std::enable_if_t<std::is_same<T, std::string>::value, void>
    smart_print(const T& str) {
        std::cout << "字符串内容: \"" << str << "\"" << std::endl;
    }
    
    template<typename T>
    std::enable_if_t<!has_begin_end<T>::value, void>
    smart_print(const T& value) {
        std::cout << "单个值: " << value << std::endl;
    }
    
    void demonstrate() {
        std::cout << "=== 实际应用案例演示 ===" << std::endl;
        
        // 测试安全减法
        std::cout << safe_subtract(10, 3) << std::endl;
        std::cout << safe_subtract(3u, 10u) << std::endl;
        
        // 测试容器操作
        std::vector<int> vec;
        int number = 42;
        safe_add_element(vec, 100);
        safe_add_element(number, 200);
        
        // 测试查找功能
        vec = {1, 2, 3, 4, 5};
        std::cout << std::boolalpha << contains(vec, 3) << std::endl;
        std::cout << std::boolalpha << contains(vec, 10) << std::endl;
        std::cout << std::boolalpha << contains(42, 42) << std::endl;
        
        // 测试智能打印
        smart_print(vec);
        smart_print(std::string("Hello SFINAE"));
        smart_print(3.14159);
        
        std::cout << std::endl;
    }
}

// ========== 6. C++17 constexpr if 对比 ==========

namespace constexpr_if_comparison {
    
    using namespace type_detection;
    
    // 传统 SFINAE 方式：需要多个函数重载
    template<typename T>
    std::enable_if_t<has_size<T>::value, size_t>
    get_size_sfinae(const T& obj) {
        return obj.size();
    }
    
    template<typename T>
    std::enable_if_t<!has_size<T>::value, size_t>
    get_size_sfinae(const T&) {
        return 0;
    }
    
    // C++17 constexpr if 方式：单个函数
    template<typename T>
    size_t get_size_constexpr_if(const T& obj) {
        if constexpr (has_size<T>::value) {
            return obj.size();
        } else {
            return 0;
        }
    }
    
    // 更复杂的例子：多条件处理
    template<typename T>
    std::enable_if_t<std::is_integral<T>::value, void>
    process_type_sfinae_style(const T& obj) {
        std::cout << "SFINAE: 处理整数类型: " << obj << std::endl;
    }
    
    template<typename T>
    std::enable_if_t<std::is_floating_point<T>::value, void>
    process_type_sfinae_style(const T& obj) {
        std::cout << "SFINAE: 处理浮点类型: " << obj << std::endl;
    }
    
    template<typename T>
    std::enable_if_t<has_size<T>::value && !std::is_arithmetic<T>::value, void>
    process_type_sfinae_style(const T& obj) {
        std::cout << "SFINAE: 处理容器类型，大小: " << obj.size() << std::endl;
    }
    
    template<typename T>
    std::enable_if_t<!std::is_arithmetic<T>::value && !has_size<T>::value, void>
    process_type_sfinae_style(const T&) {
        std::cout << "SFINAE: 处理其他类型" << std::endl;
    }
    
    // constexpr if 版本：单个函数处理所有情况
    template<typename T>
    void process_type_constexpr_if(const T& obj) {
        if constexpr (std::is_integral<T>::value) {
            std::cout << "constexpr if: 处理整数类型: " << obj << std::endl;
        } else if constexpr (std::is_floating_point<T>::value) {
            std::cout << "constexpr if: 处理浮点类型: " << obj << std::endl;
        } else if constexpr (has_size<T>::value) {
            std::cout << "constexpr if: 处理容器类型，大小: " << obj.size() << std::endl;
        } else {
            std::cout << "constexpr if: 处理其他类型" << std::endl;
        }
    }
    
    void demonstrate() {
        std::cout << "=== SFINAE vs constexpr if 对比演示 ===" << std::endl;
        
        std::vector<int> vec = {1, 2, 3};
        int number = 42;
        
        // 比较两种方式的大小获取
        std::cout << "SFINAE 方式获取大小:" << std::endl;
        std::cout << "  vector: " << get_size_sfinae(vec) << std::endl;
        std::cout << "  int: " << get_size_sfinae(number) << std::endl;
        
        std::cout << "constexpr if 方式获取大小:" << std::endl;
        std::cout << "  vector: " << get_size_constexpr_if(vec) << std::endl;
        std::cout << "  int: " << get_size_constexpr_if(number) << std::endl;
        
        // 比较复杂类型处理
        std::cout << "类型处理对比:" << std::endl;
        process_type_sfinae_style(42);
        process_type_sfinae_style(3.14);
        process_type_sfinae_style(vec);
        
        process_type_constexpr_if(42);
        process_type_constexpr_if(3.14);
        process_type_constexpr_if(vec);
        
        std::cout << std::endl;
    }
}

} // namespace sfinae_demo

// ========== 主函数：演示所有功能 ==========

int main() {
    std::cout << "🚀 SFINAE 与 std::enable_if 完整演示" << std::endl;
    std::cout << "======================================" << std::endl << std::endl;
    
    // 1. 基础 SFINAE 概念
    sfinae_demo::basic_sfinae::demonstrate();
    
    // 2. std::enable_if 使用模式
    sfinae_demo::enable_if_patterns::demonstrate();
    
    // 3. 高级类型检测
    sfinae_demo::type_detection::demonstrate();
    
    // 4. 条件函数重载
    sfinae_demo::conditional_overloading::demonstrate();
    
    // 5. 实际应用案例
    sfinae_demo::practical_examples::demonstrate();
    
    // 6. C++17 对比
    sfinae_demo::constexpr_if_comparison::demonstrate();
    
    std::cout << "🎯 演示完成！" << std::endl;
    std::cout << "通过这些示例，您可以看到 SFINAE 和 std::enable_if 的强大功能：" << std::endl;
    std::cout << "- 编译时类型检测和约束" << std::endl;
    std::cout << "- 条件函数重载和特化" << std::endl;
    std::cout << "- 类型安全的泛型编程" << std::endl;
    std::cout << "- 零运行时开销的抽象" << std::endl;
    
    return 0;
}