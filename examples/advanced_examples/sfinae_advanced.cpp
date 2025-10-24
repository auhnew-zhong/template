/**
 * SFINAE 高级技术示例
 * 演示复杂的SFINAE应用和类型检测技术
 */

#include <iostream>
#include <vector>
#include <string>
#include <type_traits>

// 1. 检测成员函数是否存在
template<typename T>
class has_size_method {
private:
    template<typename U>
    static auto test(int) -> decltype(std::declval<U>().size(), std::true_type{});
    
    template<typename>
    static std::false_type test(...);
    
public:
    static constexpr bool value = decltype(test<T>(0))::value;
};

// 2. 检测成员变量是否存在
template<typename T>
class has_value_member {
private:
    template<typename U>
    static auto test(int) -> decltype(std::declval<U>().value, std::true_type{});
    
    template<typename>
    static std::false_type test(...);
    
public:
    static constexpr bool value = decltype(test<T>(0))::value;
};

// 3. 检测类型是否可迭代
template<typename T>
class is_iterable {
private:
    template<typename U>
    static auto test(int) -> decltype(
        std::begin(std::declval<U>()),
        std::end(std::declval<U>()),
        std::true_type{}
    );
    
    template<typename>
    static std::false_type test(...);
    
public:
    static constexpr bool value = decltype(test<T>(0))::value;
};

// 4. 基于SFINAE的函数重载
template<typename T>
typename std::enable_if<has_size_method<T>::value, size_t>::type
get_container_size(const T& container) {
    return container.size();
}

template<typename T>
typename std::enable_if<!has_size_method<T>::value && is_iterable<T>::value, size_t>::type
get_container_size(const T& container) {
    size_t count = 0;
    for (auto it = std::begin(container); it != std::end(container); ++it) {
        ++count;
    }
    return count;
}

// 5. 条件性的成员函数
template<typename T>
class ConditionalProcessor {
public:
    // 只有当T有value成员时才启用此函数
    template<typename U = T>
    typename std::enable_if<has_value_member<U>::value, void>::type
    process_value() {
        T obj{};
        std::cout << "处理value成员: " << obj.value << std::endl;
    }
    
    // 只有当T可迭代时才启用此函数
    template<typename U = T>
    typename std::enable_if<is_iterable<U>::value, void>::type
    process_container(const U& container) {
        std::cout << "处理可迭代容器，大小: " << get_container_size(container) << std::endl;
        std::cout << "内容: ";
        for (const auto& item : container) {
            std::cout << item << " ";
        }
        std::cout << std::endl;
    }
};

// 6. 类型特征组合
template<typename T>
struct is_string_like {
    static constexpr bool value = 
        std::is_same<T, std::string>::value ||
        std::is_same<T, const char*>::value ||
        (std::is_array<T>::value && std::is_same<typename std::remove_extent<T>::type, char>::value);
};

// 7. 基于类型特征的函数模板
template<typename T>
typename std::enable_if<is_string_like<T>::value, void>::type
print_as_string(const T& value) {
    std::cout << "字符串类型: \"" << value << "\"" << std::endl;
}

template<typename T>
typename std::enable_if<std::is_arithmetic<T>::value && !is_string_like<T>::value, void>::type
print_as_string(const T& value) {
    std::cout << "数值类型: " << value << std::endl;
}

template<typename T>
typename std::enable_if<!std::is_arithmetic<T>::value && !is_string_like<T>::value, void>::type
print_as_string(const T& value) {
    std::cout << "其他类型 (地址): " << &value << std::endl;
}

// 测试用的结构体
struct HasValue {
    int value = 42;
};

struct NoValue {
    int data = 100;
};

int main() {
    std::cout << "=== SFINAE 高级技术示例 ===" << std::endl;
    
    // 测试成员函数检测
    std::cout << "\n1. 成员函数检测测试:" << std::endl;
    std::cout << "std::vector<int> 有 size() 方法: " << has_size_method<std::vector<int>>::value << std::endl;
    std::cout << "int 有 size() 方法: " << has_size_method<int>::value << std::endl;
    
    // 测试成员变量检测
    std::cout << "\n2. 成员变量检测测试:" << std::endl;
    std::cout << "HasValue 有 value 成员: " << has_value_member<HasValue>::value << std::endl;
    std::cout << "NoValue 有 value 成员: " << has_value_member<NoValue>::value << std::endl;
    
    // 测试可迭代性检测
    std::cout << "\n3. 可迭代性检测测试:" << std::endl;
    std::cout << "std::vector<int> 可迭代: " << is_iterable<std::vector<int>>::value << std::endl;
    std::cout << "std::string 可迭代: " << is_iterable<std::string>::value << std::endl;
    std::cout << "int 可迭代: " << is_iterable<int>::value << std::endl;
    
    // 测试基于SFINAE的函数重载
    std::cout << "\n4. 基于SFINAE的函数重载测试:" << std::endl;
    std::vector<int> vec = {1, 2, 3, 4, 5};
    std::cout << "vector 大小: " << get_container_size(vec) << std::endl;
    
    std::string str = "Hello";
    std::cout << "string 大小: " << get_container_size(str) << std::endl;
    
    // 测试条件性成员函数
    std::cout << "\n5. 条件性成员函数测试:" << std::endl;
    ConditionalProcessor<HasValue> processor1;
    processor1.process_value();
    
    ConditionalProcessor<std::vector<int>> processor2;
    processor2.process_container(vec);
    
    // 测试类型特征组合
    std::cout << "\n6. 类型特征组合测试:" << std::endl;
    std::cout << "std::string 是字符串类型: " << is_string_like<std::string>::value << std::endl;
    std::cout << "const char* 是字符串类型: " << is_string_like<const char*>::value << std::endl;
    std::cout << "int 是字符串类型: " << is_string_like<int>::value << std::endl;
    
    // 测试基于类型特征的函数模板
    std::cout << "\n7. 基于类型特征的函数模板测试:" << std::endl;
    print_as_string(std::string("Hello World"));
    print_as_string("C-style string");
    print_as_string(42);
    print_as_string(3.14);
    print_as_string(vec);
    
    return 0;
}