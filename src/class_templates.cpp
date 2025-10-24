/**
 * @file class_templates.cpp
 * @brief C++类模板演示实现文件
 * 
 * 本文件实现了各种类模板的使用示例，包括：
 * - 基础类模板的定义和使用
 * - 多参数类模板
 * - 非类型模板参数
 * - 类模板特化（全特化和偏特化）
 * - 成员模板
 * - 模板继承
 * - 模板模板参数
 * 
 * @author C++ Templates Demo
 * @date 2024
 */

#include "../include/class_templates.h"
#include <iostream>
#include <vector>
#include <list>
#include <string>

namespace cpp_templates {

// ========== ClassTemplateDemo 实现 ==========

/**
 * @brief 演示基础类模板的使用
 * 
 * 展示了SimpleContainer类模板的各种操作：
 * - 不同类型的实例化
 * - 基本的增删查改操作
 * - 拷贝构造和移动构造
 * - 迭代器的使用
 */
void ClassTemplateDemo::demonstrateBasicClassTemplate() {
    std::cout << "=== 基础类模板演示 ===" << std::endl;
    
    // 创建不同类型的SimpleContainer实例
    SimpleContainer<int> int_container{1, 2, 3, 4, 5};              // int类型容器
    SimpleContainer<std::string> string_container{"Hello", "World", "Template"}; // string类型容器
    SimpleContainer<double> double_container;                        // 空的double类型容器
    
    // 演示基本的打印操作
    std::cout << "整数容器内容: ";
    int_container.print();
    std::cout << "字符串容器内容: ";
    string_container.print();
    
    // 演示添加元素操作
    double_container.push_back(3.14);  // 添加π，调用const T&版本
    double_container.push_back(2.71);  // 添加e，调用const T&版本
    std::cout << "浮点数容器内容: ";
    double_container.print();
    
    // 演示拷贝构造和移动构造
    SimpleContainer<int> copied_container = int_container;           // 拷贝构造
    SimpleContainer<int> moved_container = std::move(copied_container); // 移动构造
    
    std::cout << "移动后的容器: ";
    moved_container.print();
    
    // 演示迭代器的使用
    std::cout << "使用迭代器遍历: ";
    for (auto it = int_container.begin(); it != int_container.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    std::cout << "基础类模板演示完成\n" << std::endl;
}

/**
 * @brief 演示多参数类模板的使用
 * 
 * 展示了KeyValuePair类模板：
 * - 不同类型组合的键值对
 * - 键值对的基本操作
 */
void ClassTemplateDemo::demonstrateMultiParameterTemplate() {
    std::cout << "=== 多参数类模板演示 ===" << std::endl;
    
    // 创建不同类型组合的KeyValuePair实例
    KeyValuePair<std::string, int> name_age("张三", 25);        // 字符串-整数对
    KeyValuePair<int, std::string> id_name(1001, "李四");       // 整数-字符串对
    KeyValuePair<std::string, double> product_price("苹果", 5.99);
    
    // 打印键值对
    name_age.print();
    id_name.print();
    product_price.print();
    
    // 修改值
    name_age.setValue(26);
    std::cout << "修改年龄后: ";
    name_age.print();
    
    std::cout << "多参数类模板演示完成\n" << std::endl;
}

void ClassTemplateDemo::demonstrateNonTypeTemplate() {
    std::cout << "=== 非类型模板参数演示 ===" << std::endl;
    
    // 创建不同大小的固定数组
    FixedArray<int, 5> int_array{1, 2, 3, 4, 5};
    FixedArray<double, 3> double_array{1.1, 2.2, 3.3};
    FixedArray<std::string, 4> string_array{"A", "B", "C"};  // 第4个元素将是默认值
    
    // 打印数组
    int_array.print();
    double_array.print();
    string_array.print();
    
    // 填充数组
    FixedArray<char, 10> char_array;
    char_array.fill('X');
    char_array.print();
    
    // 使用范围for循环
    std::cout << "使用范围for循环: ";
    for (const auto& item : int_array) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
    
    // 编译时大小
    std::cout << "int_array编译时大小: " << int_array.size() << std::endl;
    
    std::cout << "非类型模板参数演示完成\n" << std::endl;
}

void ClassTemplateDemo::demonstrateTemplateSpecialization() {
    std::cout << "=== 类模板特化演示 ===" << std::endl;
    
    // 使用通用模板
    Printer<int>::print(42);
    Printer<double>::print(3.14);
    
    // 使用特化模板
    Printer<std::string>::print("Hello Template");
    Printer<bool>::print(true);
    Printer<bool>::print(false);
    
    // 使用偏特化模板（指针类型）
    int value = 100;
    int* ptr = &value;
    int* null_ptr = nullptr;
    
    Printer<int*>::print(ptr);
    Printer<int*>::print(null_ptr);
    
    std::string str = "World";
    std::string* str_ptr = &str;
    Printer<std::string*>::print(str_ptr);
    
    std::cout << "类模板特化演示完成\n" << std::endl;
}

void ClassTemplateDemo::demonstrateMemberTemplate() {
    std::cout << "=== 成员模板演示 ===" << std::endl;
    
    MemberTemplateDemo demo;
    
    // 成员函数模板
    demo.store(42);
    demo.store(3.14);
    demo.store(std::string("Hello"));
    demo.store('A');
    
    // 成员函数模板比较
    std::cout << "比较 10 和 10.0: " << demo.compare(10, 10.0) << std::endl;
    std::cout << "比较 5 和 3.14: " << demo.compare(5, 3.14) << std::endl;
    
    // 成员类模板
    MemberTemplateDemo::InnerContainer<int> int_inner(42);
    MemberTemplateDemo::InnerContainer<std::string> string_inner("Hello Inner");
    
    int_inner.print();
    string_inner.print();
    
    // 修改内部数据
    int_inner.set(100);
    int_inner.print();
    
    std::cout << "成员模板演示完成\n" << std::endl;
}

void ClassTemplateDemo::demonstrateTemplateInheritance() {
    std::cout << "=== 模板继承演示 ===" << std::endl;
    
    // 创建基类对象
    BaseTemplate<int> base(42);
    base.print();
    
    // 创建派生类对象
    DerivedTemplate<int, std::string> derived(100, "额外信息");
    derived.print();
    
    // 多态使用
    BaseTemplate<int>* ptr = &derived;
    std::cout << "通过基类指针调用: ";
    ptr->print();
    
    // 访问派生类特有功能
    std::cout << "派生类额外数据: " << derived.getExtraData() << std::endl;
    
    // 不同类型组合
    DerivedTemplate<std::string, double> string_derived("基础数据", 3.14);
    string_derived.print();
    
    std::cout << "模板继承演示完成\n" << std::endl;
}

void ClassTemplateDemo::demonstrateTemplateTemplateParameter() {
    std::cout << "=== 模板模板参数演示 ===" << std::endl;
    
    // 使用默认容器（std::vector）
    ContainerAdapter<int> vector_adapter;  // 使用默认的std::vector
    vector_adapter.add(1);
    vector_adapter.add(2);
    vector_adapter.add(3);
    std::cout << "使用vector作为底层容器: ";
    vector_adapter.print();
    
    // 使用std::list作为底层容器
    ContainerAdapter<std::string, std::list> list_adapter;
    list_adapter.add("Hello");
    list_adapter.add("Template");
    list_adapter.add("World");
    std::cout << "使用list作为底层容器: ";
    list_adapter.print();
    
    // 演示大小
    std::cout << "vector_adapter大小: " << vector_adapter.size() << std::endl;
    std::cout << "list_adapter大小: " << list_adapter.size() << std::endl;
    
    // 使用迭代器
    std::cout << "使用迭代器遍历vector_adapter: ";
    for (auto it = vector_adapter.begin(); it != vector_adapter.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    std::cout << "模板模板参数演示完成\n" << std::endl;
}

void ClassTemplateDemo::demonstrateAll() {
    std::cout << "========== C++ 类模板完整演示 ==========" << std::endl;
    
    demonstrateBasicClassTemplate();
    demonstrateMultiParameterTemplate();
    demonstrateNonTypeTemplate();
    demonstrateTemplateSpecialization();
    demonstrateMemberTemplate();
    demonstrateTemplateInheritance();
    demonstrateTemplateTemplateParameter();
    
    std::cout << "========== 类模板演示完成 ==========" << std::endl;
}

} // namespace cpp_templates