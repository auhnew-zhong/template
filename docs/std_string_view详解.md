# std::string_view 详解

## 目录
1. [基本概念](#基本概念)
2. [核心特性](#核心特性)
3. [优势与性能](#优势与性能)
4. [使用场景](#使用场景)
5. [API 接口](#api-接口)
6. [与 std::string 的对比](#与-stdstring-的对比)
7. [常见陷阱](#常见陷阱)
8. [最佳实践](#最佳实践)
9. [实际应用案例](#实际应用案例)
10. [总结](#总结)

## 基本概念

`std::string_view` 是 C++17 引入的一个轻量级字符串视图类，它提供了对字符序列的只读访问，而不拥有这些字符的所有权。

### 核心思想
- **非拥有性**：不拥有字符串数据，只是对现有字符串的"视图"
- **轻量级**：通常只包含指针和长度信息
- **只读访问**：提供只读的字符串操作接口
- **零拷贝**：避免不必要的字符串复制

### 基本语法
```cpp
#include <string_view>

std::string_view sv = "Hello, World!";  // 从字符串字面量创建
std::string str = "Example";
std::string_view sv2 = str;             // 从 std::string 创建
```

## 核心特性

### 1. 内存布局
```cpp
class string_view {
private:
    const char* data_;    // 指向字符数据的指针
    size_t size_;         // 字符串长度
public:
    // ... 成员函数
};
```

### 2. 构造方式
- 从字符串字面量构造
- 从 `std::string` 构造
- 从 C 风格字符串构造
- 从字符数组构造
- 子字符串构造

### 3. 生命周期管理
`string_view` 不管理底层字符串的生命周期，使用者必须确保：
- 底层字符串在 `string_view` 使用期间保持有效
- 避免悬空指针问题

## 优势与性能

### 1. 性能优势

#### 避免不必要的拷贝
```cpp
// 传统方式 - 可能发生拷贝
void process_string(const std::string& str) {
    // 处理字符串
}

// 使用 string_view - 零拷贝
void process_string(std::string_view sv) {
    // 处理字符串视图
}
```

#### 内存效率
- `std::string`：通常 24-32 字节（包含动态分配的缓冲区）
- `std::string_view`：通常 16 字节（指针 + 长度）

#### 时间复杂度
| 操作 | std::string | std::string_view |
|------|-------------|------------------|
| 构造 | O(n) 拷贝 | O(1) 引用 |
| 子字符串 | O(n) 拷贝 | O(1) 视图 |
| 比较 | O(n) | O(n) |
| 查找 | O(n) | O(n) |

### 2. 兼容性优势
- 可以接受多种字符串类型
- 统一的字符串处理接口
- 减少函数重载的需要

## 使用场景

### 1. 函数参数
```cpp
// 推荐：使用 string_view 作为只读字符串参数
void log_message(std::string_view message) {
    std::cout << "[LOG] " << message << std::endl;
}

// 可以接受多种类型
log_message("字面量");
log_message(std::string("std::string"));
log_message(char_array);
```

### 2. 字符串解析
```cpp
std::vector<std::string_view> split(std::string_view text, char delimiter) {
    std::vector<std::string_view> result;
    size_t start = 0;
    size_t end = text.find(delimiter);
    
    while (end != std::string_view::npos) {
        result.push_back(text.substr(start, end - start));
        start = end + 1;
        end = text.find(delimiter, start);
    }
    result.push_back(text.substr(start));
    return result;
}
```

### 3. 配置和常量
```cpp
class Config {
private:
    static constexpr std::string_view DEFAULT_HOST = "localhost";
    static constexpr std::string_view DEFAULT_PORT = "8080";
    
public:
    std::string_view get_host() const { return DEFAULT_HOST; }
    std::string_view get_port() const { return DEFAULT_PORT; }
};
```

## API 接口

### 1. 构造函数
```cpp
string_view();                              // 默认构造
string_view(const char* str);               // C 字符串
string_view(const char* str, size_t len);   // 指定长度
string_view(const std::string& str);        // std::string
```

### 2. 访问操作
```cpp
char operator[](size_t pos) const;          // 下标访问
char at(size_t pos) const;                  // 安全访问
const char* data() const;                   // 获取指针
char front() const;                         // 第一个字符
char back() const;                          // 最后一个字符
```

### 3. 容量操作
```cpp
size_t size() const;                        // 长度
size_t length() const;                      // 长度（同 size）
bool empty() const;                         // 是否为空
size_t max_size() const;                    // 最大长度
```

### 4. 修改操作
```cpp
void remove_prefix(size_t n);               // 移除前缀
void remove_suffix(size_t n);               // 移除后缀
void swap(string_view& other);              // 交换
```

### 5. 子字符串操作
```cpp
string_view substr(size_t pos = 0, size_t len = npos) const;
```

### 6. 查找操作
```cpp
size_t find(string_view sv, size_t pos = 0) const;
size_t find(char c, size_t pos = 0) const;
size_t rfind(string_view sv, size_t pos = npos) const;
size_t find_first_of(string_view sv, size_t pos = 0) const;
size_t find_last_of(string_view sv, size_t pos = npos) const;
size_t find_first_not_of(string_view sv, size_t pos = 0) const;
size_t find_last_not_of(string_view sv, size_t pos = npos) const;
```

### 7. 比较操作
```cpp
int compare(string_view sv) const;
bool starts_with(string_view sv) const;     // C++20
bool ends_with(string_view sv) const;       // C++20
```

## 与 std::string 的对比

| 特性 | std::string | std::string_view |
|------|-------------|------------------|
| **所有权** | 拥有字符串数据 | 不拥有，只是视图 |
| **内存分配** | 动态分配 | 不分配内存 |
| **拷贝成本** | O(n) | O(1) |
| **修改能力** | 可修改 | 只读 |
| **生命周期** | 自管理 | 依赖底层字符串 |
| **空终止符** | 保证有 '\0' | 不保证 |
| **C 兼容性** | c_str() 返回 C 字符串 | data() 可能不以 '\0' 结尾 |

### 转换关系
```cpp
// string_view -> string
std::string_view sv = "hello";
std::string str(sv);                    // 显式构造
std::string str2 = std::string(sv);     // 显式转换

// string -> string_view
std::string str = "world";
std::string_view sv = str;              // 隐式转换
```

## 常见陷阱

### 1. 悬空指针问题
```cpp
// ❌ 危险：临时对象被销毁
std::string_view get_temp_string() {
    std::string temp = "temporary";
    return temp;  // temp 在函数结束时被销毁
}

// ✅ 安全：返回字面量
std::string_view get_literal() {
    return "literal";  // 字面量有静态存储期
}
```

### 2. 修改底层字符串
```cpp
std::string str = "original";
std::string_view sv = str;

str = "modified";  // ❌ sv 现在指向无效内存
// 使用 sv 可能导致未定义行为
```

### 3. 空终止符假设
```cpp
std::string_view sv = "hello world";
sv.remove_suffix(6);  // sv 现在是 "hello"

// ❌ 危险：data() 可能不以 '\0' 结尾
const char* c_str = sv.data();  // 不保证空终止
printf("%s", c_str);            // 可能打印额外字符

// ✅ 安全：转换为 string
std::string safe_str(sv);
printf("%s", safe_str.c_str());
```

### 4. 容器中的生命周期
```cpp
std::vector<std::string_view> views;

{
    std::string temp = "temporary";
    views.push_back(temp);  // ❌ temp 离开作用域后失效
}

// 使用 views[0] 是未定义行为
```

## 最佳实践

### 1. 函数参数设计
```cpp
// ✅ 推荐：只读字符串参数使用 string_view
void process_text(std::string_view text);

// ✅ 需要修改时使用 string&
void modify_text(std::string& text);

// ✅ 需要拷贝时使用 string
std::string create_modified_text(std::string_view original);
```

### 2. 返回值设计
```cpp
// ✅ 返回成员变量的视图
class TextProcessor {
    std::string data_;
public:
    std::string_view get_data() const { return data_; }
};

// ❌ 不要返回临时对象的视图
std::string_view bad_function() {
    return std::string("temp");  // 危险！
}
```

### 3. 存储考虑
```cpp
// ✅ 短期使用
void process_immediately(std::string_view sv) {
    // 立即处理，不存储
}

// ❌ 长期存储需谨慎
class BadStorage {
    std::string_view stored_view_;  // 危险：可能悬空
};

// ✅ 长期存储使用 string
class GoodStorage {
    std::string stored_string_;     // 安全：拥有数据
};
```

### 4. 与 C API 交互
```cpp
// ✅ 安全的 C API 调用
void call_c_function(std::string_view sv) {
    std::string null_terminated(sv);
    c_function(null_terminated.c_str());
}

// 或者使用 C++20 的 ends_with 检查
void safe_c_call(std::string_view sv) {
    if (sv.data()[sv.size()] == '\0') {
        c_function(sv.data());  // 已知是空终止的
    } else {
        std::string temp(sv);
        c_function(temp.c_str());
    }
}
```

## 实际应用案例

### 1. 高性能字符串处理
```cpp
class FastStringProcessor {
public:
    // 零拷贝的字符串分析
    struct StringStats {
        size_t word_count;
        size_t line_count;
        size_t char_count;
    };
    
    static StringStats analyze(std::string_view text) {
        StringStats stats{0, 0, text.size()};
        
        bool in_word = false;
        for (char c : text) {
            if (c == '\n') {
                ++stats.line_count;
            }
            
            if (std::isspace(c)) {
                in_word = false;
            } else if (!in_word) {
                in_word = true;
                ++stats.word_count;
            }
        }
        
        return stats;
    }
};
```

### 2. 配置文件解析
```cpp
class ConfigParser {
public:
    static std::pair<std::string_view, std::string_view> 
    parse_key_value(std::string_view line) {
        auto pos = line.find('=');
        if (pos == std::string_view::npos) {
            return {"", ""};
        }
        
        auto key = line.substr(0, pos);
        auto value = line.substr(pos + 1);
        
        // 去除空白字符
        key = trim(key);
        value = trim(value);
        
        return {key, value};
    }
    
private:
    static std::string_view trim(std::string_view sv) {
        auto start = sv.find_first_not_of(" \t\n\r");
        if (start == std::string_view::npos) return "";
        
        auto end = sv.find_last_not_of(" \t\n\r");
        return sv.substr(start, end - start + 1);
    }
};
```

### 3. 模板函数优化
```cpp
// 通用的字符串处理模板
template<typename StringType>
bool contains_word(const StringType& text, std::string_view word) {
    std::string_view sv = text;  // 统一转换为 string_view
    
    size_t pos = 0;
    while ((pos = sv.find(word, pos)) != std::string_view::npos) {
        // 检查是否是完整单词
        bool word_start = (pos == 0) || std::isspace(sv[pos - 1]);
        bool word_end = (pos + word.size() == sv.size()) || 
                       std::isspace(sv[pos + word.size()]);
        
        if (word_start && word_end) {
            return true;
        }
        
        pos += word.size();
    }
    
    return false;
}
```

## 总结

### 核心优势
1. **性能优化**：避免不必要的字符串拷贝
2. **内存效率**：轻量级的字符串表示
3. **接口统一**：可接受多种字符串类型
4. **零成本抽象**：编译时优化，运行时无额外开销

### 使用原则
1. **函数参数**：优先使用 `string_view` 作为只读字符串参数
2. **返回值**：谨慎返回 `string_view`，确保底层数据有效
3. **存储**：避免长期存储 `string_view`，考虑使用 `string`
4. **C 兼容**：需要空终止符时显式转换为 `string`

### 注意事项
1. **生命周期管理**：确保底层字符串在使用期间有效
2. **空终止符**：不要假设 `data()` 返回空终止的字符串
3. **修改安全**：底层字符串修改会影响所有相关的 `string_view`
4. **容器存储**：在容器中存储 `string_view` 需要特别小心

`std::string_view` 是现代 C++ 中重要的性能优化工具，正确使用可以显著提升字符串处理的效率，但需要注意生命周期和安全性问题。