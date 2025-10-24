#include "../include/class_templates.h"
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::cout << "=== C++ 类模板编程演示 ===" << std::endl;
    
    // 演示所有类模板功能
    cpp_templates::ClassTemplateDemo::demonstrateAll();
    
    std::cout << "\n=== 额外的类模板示例 ===" << std::endl;
    
    // 1. 基础容器模板
    std::cout << "1. 基础容器模板:" << std::endl;
    cpp_templates::SimpleContainer<int> int_container;
    int_container.push_back(10);
    int_container.push_back(20);
    int_container.push_back(30);
    
    std::cout << "容器大小: " << int_container.size() << std::endl;
    std::cout << "容器内容: ";
    for (size_t i = 0; i < int_container.size(); ++i) {
        std::cout << int_container[i] << " ";
    }
    std::cout << std::endl;
    
    // 2. 键值对模板
    std::cout << "\n2. 键值对模板:" << std::endl;
    cpp_templates::KeyValuePair<std::string, int> kv_pair("age", 25);
    std::cout << "键值对: " << kv_pair.getKey() << " = " << kv_pair.getValue() << std::endl;
    
    kv_pair.setValue(30);
    std::cout << "更新后: " << kv_pair.getKey() << " = " << kv_pair.getValue() << std::endl;
    
    // 3. 固定大小数组
    std::cout << "\n3. 固定大小数组模板:" << std::endl;
    cpp_templates::FixedArray<double, 5> fixed_array;
    for (size_t i = 0; i < 5; ++i) {
        fixed_array[i] = (i + 1) * 1.5;
    }
    
    std::cout << "固定数组内容: ";
    for (size_t i = 0; i < 5; ++i) {
        std::cout << fixed_array[i] << " ";
    }
    std::cout << std::endl;
    
    // 4. 打印器特化
    std::cout << "\n4. 类模板特化示例:" << std::endl;
    cpp_templates::Printer<int>::print(42);
    cpp_templates::Printer<std::string>::print("Hello, Templates!");
    cpp_templates::Printer<bool>::print(true);
    cpp_templates::Printer<bool>::print(false);
    
    // 5. 成员模板演示
    std::cout << "\n5. 成员模板演示:" << std::endl;
    cpp_templates::MemberTemplateDemo demo;
    demo.store(100);
    demo.store("Member Template");
    demo.store(3.14159);
    
    // 6. 模板继承
    std::cout << "\n6. 模板继承演示:" << std::endl;
    cpp_templates::DerivedTemplate<std::string, int> derived("Base Data", 42);
    derived.print();
    
    // 7. 模板模板参数
    std::cout << "\n7. 模板模板参数演示:" << std::endl;
    cpp_templates::ContainerAdapter<int> vector_adapter;
    vector_adapter.add(1);
    vector_adapter.add(2);
    vector_adapter.add(3);
    
    std::cout << "适配器容器大小: " << vector_adapter.size() << std::endl;
    vector_adapter.print();
    
    // 8. 移动语义演示
    std::cout << "\n8. 移动语义演示:" << std::endl;
    cpp_templates::SimpleContainer<std::string> string_container;
    string_container.push_back("First");
    string_container.push_back("Second");
    
    // 移动构造
    cpp_templates::SimpleContainer<std::string> moved_container = std::move(string_container);
    std::cout << "移动后容器大小: " << moved_container.size() << std::endl;
    std::cout << "原容器大小: " << string_container.size() << std::endl;
    
    std::cout << "\n=== 类模板演示完成 ===" << std::endl;
    return 0;
}