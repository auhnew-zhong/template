/**
 * 模板元编程高级技术示例
 * 演示编译时计算、类型操作和高级元编程技术
 */

#include <iostream>
#include <type_traits>
#include <tuple>

// 1. 编译时斐波那契数列
template<int N>
struct Fibonacci {
    static constexpr int value = Fibonacci<N-1>::value + Fibonacci<N-2>::value;
};

template<>
struct Fibonacci<0> {
    static constexpr int value = 0;
};

template<>
struct Fibonacci<1> {
    static constexpr int value = 1;
};

// 2. 编译时质数检测
template<int N, int Divisor = N-1>
struct IsPrime {
    static constexpr bool value = (N % Divisor != 0) && IsPrime<N, Divisor-1>::value;
};

template<int N>
struct IsPrime<N, 1> {
    static constexpr bool value = true;
};

template<>
struct IsPrime<1, 0> {
    static constexpr bool value = false;
};

// 3. 类型列表操作
template<typename... Types>
struct TypeList {};

// 获取类型列表长度
template<typename List>
struct Length;

template<typename... Types>
struct Length<TypeList<Types...>> {
    static constexpr size_t value = sizeof...(Types);
};

// 获取类型列表中的第一个类型
template<typename List>
struct Head;

template<typename First, typename... Rest>
struct Head<TypeList<First, Rest...>> {
    using type = First;
};

// 获取类型列表的尾部
template<typename List>
struct Tail;

template<typename First, typename... Rest>
struct Tail<TypeList<First, Rest...>> {
    using type = TypeList<Rest...>;
};

// 4. 类型查找
template<typename T, typename List>
struct Contains;

template<typename T>
struct Contains<T, TypeList<>> {
    static constexpr bool value = false;
};

template<typename T, typename First, typename... Rest>
struct Contains<T, TypeList<First, Rest...>> {
    static constexpr bool value = std::is_same<T, First>::value || 
                                  Contains<T, TypeList<Rest...>>::value;
};

// 5. 类型索引查找
template<typename T, typename List, size_t Index = 0>
struct IndexOf;

template<typename T, size_t Index>
struct IndexOf<T, TypeList<>, Index> {
    static constexpr size_t value = static_cast<size_t>(-1); // 未找到
};

template<typename T, typename First, typename... Rest, size_t Index>
struct IndexOf<T, TypeList<First, Rest...>, Index> {
    static constexpr size_t value = std::is_same<T, First>::value ? 
                                    Index : IndexOf<T, TypeList<Rest...>, Index + 1>::value;
};

// 6. 编译时字符串
template<char... Chars>
struct CompileTimeString {
    static constexpr char value[] = {Chars..., '\0'};
    static constexpr size_t length = sizeof...(Chars);
};

template<char... Chars>
constexpr char CompileTimeString<Chars...>::value[];

// 7. 条件类型选择
template<bool Condition, typename TrueType, typename FalseType>
struct Conditional {
    using type = TrueType;
};

template<typename TrueType, typename FalseType>
struct Conditional<false, TrueType, FalseType> {
    using type = FalseType;
};

// 8. 类型转换链
template<typename From, typename To>
struct TypeConverter {
    static To convert(const From& value) {
        return static_cast<To>(value);
    }
};

// 特化：字符串到整数
template<>
struct TypeConverter<std::string, int> {
    static int convert(const std::string& value) {
        return std::stoi(value);
    }
};

// 9. 编译时最大值计算
template<int... Values>
struct Max;

template<int First>
struct Max<First> {
    static constexpr int value = First;
};

template<int First, int Second, int... Rest>
struct Max<First, Second, Rest...> {
    static constexpr int value = First > Second ? 
                                 Max<First, Rest...>::value : 
                                 Max<Second, Rest...>::value;
};

// 10. 函数对象包装器
template<typename F>
struct FunctionWrapper {
    F func;
    
    FunctionWrapper(F f) : func(f) {}
    
    template<typename... Args>
    auto operator()(Args&&... args) -> decltype(func(std::forward<Args>(args)...)) {
        std::cout << "调用函数包装器" << std::endl;
        return func(std::forward<Args>(args)...);
    }
};

template<typename F>
FunctionWrapper<F> make_wrapper(F func) {
    return FunctionWrapper<F>(func);
}

// 测试函数
void test_compile_time_calculations() {
    std::cout << "\n=== 编译时计算测试 ===" << std::endl;
    
    std::cout << "斐波那契数列:" << std::endl;
    std::cout << "  Fib(0) = " << Fibonacci<0>::value << std::endl;
    std::cout << "  Fib(5) = " << Fibonacci<5>::value << std::endl;
    std::cout << "  Fib(10) = " << Fibonacci<10>::value << std::endl;
    
    std::cout << "\n质数检测:" << std::endl;
    std::cout << "  IsPrime(7) = " << IsPrime<7>::value << std::endl;
    std::cout << "  IsPrime(8) = " << IsPrime<8>::value << std::endl;
    std::cout << "  IsPrime(17) = " << IsPrime<17>::value << std::endl;
    
    std::cout << "\n编译时最大值:" << std::endl;
    std::cout << "  Max(1, 5, 3, 9, 2) = " << Max<1, 5, 3, 9, 2>::value << std::endl;
}

void test_type_operations() {
    std::cout << "\n=== 类型操作测试 ===" << std::endl;
    
    using TestList = TypeList<int, double, std::string, char>;
    
    std::cout << "类型列表操作:" << std::endl;
    std::cout << "  列表长度: " << Length<TestList>::value << std::endl;
    std::cout << "  包含int: " << Contains<int, TestList>::value << std::endl;
    std::cout << "  包含float: " << Contains<float, TestList>::value << std::endl;
    std::cout << "  double的索引: " << IndexOf<double, TestList>::value << std::endl;
    std::cout << "  float的索引: " << IndexOf<float, TestList>::value << std::endl;
    
    // 条件类型选择
    using SelectedType = typename Conditional<true, int, double>::type;
    std::cout << "  条件选择类型是int: " << std::is_same<SelectedType, int>::value << std::endl;
}

void test_advanced_features() {
    std::cout << "\n=== 高级特性测试 ===" << std::endl;
    
    // 编译时字符串
    CompileTimeString<'H', 'e', 'l', 'l', 'o'> hello;
    std::cout << "编译时字符串: " << hello.value << " (长度: " << hello.length << ")" << std::endl;
    
    // 类型转换
    std::cout << "\n类型转换测试:" << std::endl;
    int intValue = TypeConverter<double, int>::convert(3.14);
    std::cout << "  double到int: " << intValue << std::endl;
    
    int stringToInt = TypeConverter<std::string, int>::convert("123");
    std::cout << "  string到int: " << stringToInt << std::endl;
    
    // 函数包装器
    std::cout << "\n函数包装器测试:" << std::endl;
    auto add = [](int a, int b) { return a + b; };
    auto wrapped_add = make_wrapper(add);
    int result = wrapped_add(5, 3);
    std::cout << "  包装后的加法结果: " << result << std::endl;
}

int main() {
    std::cout << "=== 模板元编程高级技术示例 ===" << std::endl;
    
    test_compile_time_calculations();
    test_type_operations();
    test_advanced_features();
    
    return 0;
}