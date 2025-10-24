#pragma once

#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <type_traits>
#include <initializer_list>

namespace cpp_templates {

// ========== 基础类模板 ==========

/**
 * @brief 基础类模板 - 简单的容器类
 * @tparam T 存储的元素类型
 */
template<typename T>
class SimpleContainer {
private:
    std::vector<T> data_;

public:
    // 默认构造函数
    SimpleContainer() = default;
    
    // 初始化列表构造函数
    SimpleContainer(std::initializer_list<T> init) : data_(init) {}
    
    // 拷贝构造函数
    SimpleContainer(const SimpleContainer& other) : data_(other.data_) {
        std::cout << "SimpleContainer 拷贝构造" << std::endl;
    }
    
    // 移动构造函数
    SimpleContainer(SimpleContainer&& other) noexcept : data_(std::move(other.data_)) {
        std::cout << "SimpleContainer 移动构造" << std::endl;
    }
    
    // 拷贝赋值运算符
    SimpleContainer& operator=(const SimpleContainer& other) {
        if (this != &other) {
            data_ = other.data_;
            std::cout << "SimpleContainer 拷贝赋值" << std::endl;
        }
        return *this;
    }
    
    // 移动赋值运算符
    SimpleContainer& operator=(SimpleContainer&& other) noexcept {
        if (this != &other) {
            data_ = std::move(other.data_);
            std::cout << "SimpleContainer 移动赋值" << std::endl;
        }
        return *this;
    }
    
    // 添加元素
    void push_back(const T& value) { data_.push_back(value); }
    void push_back(T&& value) { data_.push_back(std::move(value)); }
    
    // 获取大小
    size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }
    
    // 访问元素
    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }
    
    // 迭代器支持
    typename std::vector<T>::iterator begin() { return data_.begin(); }
    typename std::vector<T>::iterator end() { return data_.end(); }
    typename std::vector<T>::const_iterator begin() const { return data_.begin(); }
    typename std::vector<T>::const_iterator end() const { return data_.end(); }
    
    // 打印内容
    void print() const {
        std::cout << "SimpleContainer内容: ";
        for (const auto& item : data_) {
            std::cout << item << " ";
        }
        std::cout << std::endl;
    }
};

// ========== 多模板参数类模板 ==========

/**
 * @brief 键值对容器类模板
 * @tparam Key 键类型
 * @tparam Value 值类型
 */
template<typename Key, typename Value>
class KeyValuePair {
private:
    Key key_;
    Value value_;

public:
    // 构造函数
    KeyValuePair() = default;
    KeyValuePair(const Key& key, const Value& value) : key_(key), value_(value) {}
    
    // 获取键值
    const Key& getKey() const { return key_; }
    const Value& getValue() const { return value_; }
    
    // 设置键值
    void setKey(const Key& key) { key_ = key; }
    void setValue(const Value& value) { value_ = value; }
    
    // 打印
    void print() const {
        std::cout << "KeyValuePair: [" << key_ << " => " << value_ << "]" << std::endl;
    }
};

// ========== 非类型模板参数类模板 ==========

/**
 * @brief 固定大小数组类模板
 * @tparam T 元素类型
 * @tparam N 数组大小
 */
template<typename T, size_t N>
class FixedArray {
private:
    T data_[N];

public:
    // 构造函数
    FixedArray() {
        // 默认初始化
        for (size_t i = 0; i < N; ++i) {
            data_[i] = T{};
        }
    }
    
    // 初始化列表构造函数
    FixedArray(std::initializer_list<T> init) {
        size_t i = 0;
        for (const auto& item : init) {
            if (i < N) {
                data_[i++] = item;
            }
        }
        // 剩余元素默认初始化
        for (; i < N; ++i) {
            data_[i] = T{};
        }
    }
    
    // 访问元素
    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }
    
    // 获取大小
    constexpr size_t size() const { return N; }
    
    // 迭代器支持
    T* begin() { return data_; }
    T* end() { return data_ + N; }
    const T* begin() const { return data_; }
    const T* end() const { return data_ + N; }
    
    // 填充数组
    void fill(const T& value) {
        for (size_t i = 0; i < N; ++i) {
            data_[i] = value;
        }
    }
    
    // 打印内容
    void print() const {
        std::cout << "FixedArray<" << N << ">: ";
        for (size_t i = 0; i < N; ++i) {
            std::cout << data_[i] << " ";
        }
        std::cout << std::endl;
    }
};

// ========== 类模板特化 ==========

/**
 * @brief 通用的打印器类模板
 * @tparam T 要打印的类型
 */
template<typename T>
class Printer {
public:
    static void print(const T& value) {
        std::cout << "通用打印器: " << value << std::endl;
    }
};

// 特化版本：字符串类型
template<>
class Printer<std::string> {
public:
    static void print(const std::string& value) {
        std::cout << "字符串特化打印器: \"" << value << "\"" << std::endl;
    }
};

// 特化版本：布尔类型
template<>
class Printer<bool> {
public:
    static void print(const bool& value) {
        std::cout << "布尔特化打印器: " << (value ? "真" : "假") << std::endl;
    }
};

// 偏特化版本：指针类型
template<typename T>
class Printer<T*> {
public:
    static void print(T* const& value) {
        if (value) {
            std::cout << "指针特化打印器: " << *value << " (地址: " << value << ")" << std::endl;
        } else {
            std::cout << "指针特化打印器: nullptr" << std::endl;
        }
    }
};

// ========== 成员模板 ==========

/**
 * @brief 包含成员模板的类
 */
class MemberTemplateDemo {
public:
    /**
     * @brief 成员函数模板 - 转换并存储值
     * @tparam T 输入类型
     * @param value 输入值
     */
    template<typename T>
    void store(const T& value) {
        std::cout << "存储值: " << value << " (类型大小: " << sizeof(T) << " 字节)" << std::endl;
    }
    
    /**
     * @brief 成员函数模板 - 比较两个不同类型的值
     * @tparam T1 第一个类型
     * @tparam T2 第二个类型
     * @param a 第一个值
     * @param b 第二个值
     * @return 比较结果
     */
    template<typename T1, typename T2>
    bool compare(const T1& a, const T2& b) {
        return static_cast<double>(a) == static_cast<double>(b);
    }
    
    /**
     * @brief 成员类模板
     * @tparam T 内部存储类型
     */
    template<typename T>
    class InnerContainer {
    private:
        T data_;
    
    public:
        InnerContainer(const T& data) : data_(data) {}
        
        const T& get() const { return data_; }
        void set(const T& data) { data_ = data; }
        
        void print() const {
            std::cout << "InnerContainer: " << data_ << std::endl;
        }
    };
};

// ========== 模板继承 ==========

/**
 * @brief 基础模板类
 * @tparam T 数据类型
 */
template<typename T>
class BaseTemplate {
protected:
    T data_;

public:
    BaseTemplate(const T& data) : data_(data) {}
    
    virtual ~BaseTemplate() = default;
    
    virtual void print() const {
        std::cout << "BaseTemplate: " << data_ << std::endl;
    }
    
    const T& getData() const { return data_; }
};

/**
 * @brief 派生模板类
 * @tparam T 数据类型
 * @tparam U 额外数据类型
 */
template<typename T, typename U>
class DerivedTemplate : public BaseTemplate<T> {
private:
    U extra_data_;

public:
    DerivedTemplate(const T& data, const U& extra) 
        : BaseTemplate<T>(data), extra_data_(extra) {}
    
    void print() const override {
        std::cout << "DerivedTemplate: " << this->data_ << ", 额外数据: " << extra_data_ << std::endl;
    }
    
    const U& getExtraData() const { return extra_data_; }
};

// ========== 模板模板参数 ==========

/**
 * @brief 使用模板模板参数的容器适配器
 * @tparam T 元素类型
 * @tparam Container 容器模板类型
 */
/**
 * @brief 模板模板参数示例 - 容器适配器
 * @tparam T 存储的元素类型
 * @tparam Container 容器模板类型，默认为std::vector
 */
template<typename T, template<typename, typename = std::allocator<T>> class Container = std::vector>
class ContainerAdapter {
private:
    Container<T> container_;

public:
    void add(const T& item) {
        container_.push_back(item);
    }
    
    size_t size() const {
        return container_.size();
    }
    
    void print() const {
        std::cout << "ContainerAdapter内容: ";
        for (const auto& item : container_) {
            std::cout << item << " ";
        }
        std::cout << std::endl;
    }
    
    // 提供迭代器访问
    auto begin() { return container_.begin(); }
    auto end() { return container_.end(); }
    auto begin() const { return container_.begin(); }
    auto end() const { return container_.end(); }
};

// ========== 演示类 ==========

/**
 * @brief 类模板演示类
 */
class ClassTemplateDemo {
public:
    /**
     * @brief 演示所有类模板功能
     */
    static void demonstrateAll();
    
private:
    static void demonstrateBasicClassTemplate();
    static void demonstrateMultiParameterTemplate();
    static void demonstrateNonTypeTemplate();
    static void demonstrateTemplateSpecialization();
    static void demonstrateMemberTemplate();
    static void demonstrateTemplateInheritance();
    static void demonstrateTemplateTemplateParameter();
};

} // namespace cpp_templates#pragma once
