# C++ Template Programming Examples

这是一个全面的C++模板编程示例项目，涵盖了从基础到高级的各种模板编程技术。

## 项目结构

```
template/
├── CMakeLists.txt          # 构建配置文件
├── README.md              # 项目说明文档
├── LEARNING_GUIDE.md      # 学习指南
├── include/               # 头文件目录
│   ├── template_metaprogramming.h  # 模板元编程示例
│   ├── function_templates.h        # 函数模板示例
│   ├── concepts_examples.h         # 概念示例（C++14兼容）
│   └── variadic_templates.h        # 可变参数模板示例
├── src/                   # 源文件目录
│   ├── template_metaprogramming.cpp
│   ├── function_templates.cpp
│   ├── concepts_examples.cpp
│   └── variadic_templates.cpp
└── examples/              # 示例程序目录
    ├── basic_examples/
    ├── advanced_examples/
    └── performance_tests/
```

## 主要内容

### 1. 模板元编程 (Template Metaprogramming)
- SFINAE (Substitution Failure Is Not An Error)
- `std::enable_if` 的使用
- 自定义类型特征 (Type Traits)
- 编译时计算
- 类型选择器

### 2. 函数模板 (Function Templates)
- 基础函数模板
- 多参数模板
- 可变参数模板
- 完美转发 (Perfect Forwarding)
- 模板特化
- 返回类型推导

### 3. 概念模拟 (Concepts Simulation)
- C++14兼容的概念实现
- 类型约束
- SFINAE与概念结合
- 函数重载解析

### 4. 可变参数模板 (Variadic Templates)
- 参数包展开
- 递归模板
- 类型操作
- 编译时字符串处理
- 索引序列

## 编译要求

- C++14 或更高版本
- 支持的编译器：
  - GCC 5.0+
  - Clang 3.4+
  - MSVC 2015+

## 构建方法

```bash
# 创建构建目录
mkdir build
cd build

# 配置项目
cmake ..

# 编译
make

# 运行示例
./template_metaprogramming_demo
./function_templates_demo
./concepts_examples_demo
./variadic_templates_demo
```

## 学习建议

1. **从基础开始**：先理解基本的函数模板和类模板
2. **循序渐进**：按照 `LEARNING_GUIDE.md` 中的顺序学习
3. **实践为主**：运行示例程序，观察输出结果
4. **深入理解**：阅读源码注释，理解实现原理

## 示例程序说明

每个示例程序都包含详细的注释和演示代码：

- `template_metaprogramming_demo`：展示SFINAE、类型特征等元编程技术
- `function_templates_demo`：演示各种函数模板技术
- `concepts_examples_demo`：展示C++14兼容的概念实现
- `variadic_templates_demo`：演示可变参数模板的各种用法

## 贡献指南

欢迎提交问题报告和改进建议！

## 许可证

本项目采用 MIT 许可证。

## 相关资源

- [C++ Reference](https://en.cppreference.com/)
- [C++ Core Guidelines](https://github.com/isocpp/CppCoreGuidelines)
- [Modern C++ Features](https://github.com/AnthonyCalandra/modern-cpp-features)