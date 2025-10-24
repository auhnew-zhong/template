#include <iostream>
#include <vector>

template<typename T>
class TestContainer {
private:
    std::vector<T> data_;

public:
    // 左值引用版本
    void push_back(const T& value) { 
        std::cout << "调用了 const T& 版本" << std::endl;
        data_.push_back(value); 
    }
    
    // 右值引用版本
    void push_back(T&& value) { 
        std::cout << "调用了 T&& 版本" << std::endl;
        data_.push_back(std::move(value)); 
    }
};

int main() {
    TestContainer<double> container;
    
    std::cout << "测试1: 字面量 3.14" << std::endl;
    container.push_back(3.14);  // 右值
    
    std::cout << "\n测试2: 变量" << std::endl;
    double x = 2.71;
    container.push_back(x);     // 左值
    
    std::cout << "\n测试3: std::move" << std::endl;
    double y = 1.41;
    container.push_back(std::move(y));  // 右值
    
    std::cout << "\n测试4: 临时对象" << std::endl;
    container.push_back(double(9.8));   // 右值
    
    return 0;
}