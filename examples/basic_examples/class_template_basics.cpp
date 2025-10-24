/**
 * 类模板基础示例
 * 演示类模板的定义、实例化和使用
 */

#include <iostream>
#include <vector>
#include <string>

// 1. 简单的类模板
template<typename T>
class SimpleContainer {
private:
    T data;
    
public:
    SimpleContainer(const T& value) : data(value) {}
    
    T get() const { return data; }
    void set(const T& value) { data = value; }
    
    void print() const {
        std::cout << "存储的值: " << data << std::endl;
    }
};

// 2. 多参数类模板
template<typename Key, typename Value>
class KeyValuePair {
private:
    Key key;
    Value value;
    
public:
    KeyValuePair(const Key& k, const Value& v) : key(k), value(v) {}
    
    Key getKey() const { return key; }
    Value getValue() const { return value; }
    
    void print() const {
        std::cout << "键: " << key << ", 值: " << value << std::endl;
    }
};

// 3. 带默认参数的类模板
template<typename T, int Size = 10>
class FixedArray {
private:
    T data[Size];
    int current_size;
    
public:
    FixedArray() : current_size(0) {}
    
    bool add(const T& item) {
        if (current_size < Size) {
            data[current_size++] = item;
            return true;
        }
        return false;
    }
    
    T get(int index) const {
        if (index >= 0 && index < current_size) {
            return data[index];
        }
        throw std::out_of_range("索引超出范围");
    }
    
    int size() const { return current_size; }
    int capacity() const { return Size; }
    
    void print() const {
        std::cout << "数组内容 (大小: " << current_size << "/" << Size << "): ";
        for (int i = 0; i < current_size; ++i) {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }
};

// 4. 类模板特化
template<typename T>
class Printer {
public:
    void print(const T& value) {
        std::cout << "通用打印: " << value << std::endl;
    }
};

// 特化版本：针对字符串
template<>
class Printer<std::string> {
public:
    void print(const std::string& value) {
        std::cout << "字符串打印: \"" << value << "\"" << std::endl;
    }
};

// 5. 成员函数模板
template<typename T>
class Converter {
public:
    template<typename U>
    U convert(const T& value) {
        return static_cast<U>(value);
    }
    
    template<typename U>
    void printConversion(const T& value) {
        U converted = convert<U>(value);
        std::cout << "转换 " << value << " 到类型 " 
                  << typeid(U).name() << ": " << converted << std::endl;
    }
};

int main() {
    std::cout << "=== 类模板基础示例 ===" << std::endl;
    
    // 测试简单类模板
    std::cout << "\n1. 简单类模板测试:" << std::endl;
    SimpleContainer<int> intContainer(42);
    intContainer.print();
    
    SimpleContainer<std::string> stringContainer("Hello Template");
    stringContainer.print();
    
    // 测试多参数类模板
    std::cout << "\n2. 多参数类模板测试:" << std::endl;
    KeyValuePair<std::string, int> pair1("age", 25);
    pair1.print();
    
    KeyValuePair<int, double> pair2(1, 3.14159);
    pair2.print();
    
    // 测试带默认参数的类模板
    std::cout << "\n3. 带默认参数的类模板测试:" << std::endl;
    FixedArray<int> defaultArray;  // 使用默认大小10
    for (int i = 1; i <= 5; ++i) {
        defaultArray.add(i * i);
    }
    defaultArray.print();
    
    FixedArray<std::string, 3> smallArray;  // 指定大小为3
    smallArray.add("First");
    smallArray.add("Second");
    smallArray.add("Third");
    smallArray.print();
    
    // 测试类模板特化
    std::cout << "\n4. 类模板特化测试:" << std::endl;
    Printer<int> intPrinter;
    intPrinter.print(123);
    
    Printer<std::string> stringPrinter;
    stringPrinter.print("Hello World");
    
    // 测试成员函数模板
    std::cout << "\n5. 成员函数模板测试:" << std::endl;
    Converter<double> converter;
    converter.printConversion<int>(3.14159);
    converter.printConversion<float>(2.71828);
    
    return 0;
}