# C++ Template Programming Examples

一个全面的C++模板编程学习项目，包含丰富的示例、测试和文档。

## 📋 项目概述

本项目提供了C++模板编程的完整学习资源，涵盖从基础到高级的各种模板技术：

- **函数模板** - 基础模板、多参数模板、变参模板等
- **类模板** - 类模板基础、特化、继承、模板模板参数等  
- **模板元编程** - SFINAE、类型特征、编译时计算等
- **变参模板** - 参数包展开、递归模板、完美转发等
- **概念与约束** - C++20概念、类型约束、SFINAE应用等
- **性能优化** - 编译时优化、模板性能分析等

## 🏗️ 项目结构

```
template/
├── include/                 # 头文件
│   ├── function_templates.h      # 函数模板定义
│   ├── class_templates.h         # 类模板定义
│   ├── template_metaprogramming.h # 元编程技术
│   ├── variadic_templates.h      # 变参模板
│   └── concepts_examples.h       # 概念示例
├── src/                     # 源文件实现
├── tests/                   # 测试文件
├── examples/                # 示例程序
│   ├── basic_examples/           # 基础示例
│   ├── advanced_examples/        # 高级示例
│   └── performance_tests/        # 性能测试
├── docs/                    # 文档
├── CMakeLists.txt          # CMake构建配置
└── Makefile               # Make构建配置
```

## 🚀 快速开始

### 环境要求

- C++14或更高版本的编译器 (推荐GCC 7+或Clang 6+)
- CMake 3.10+ 或 Make
- Linux/macOS/Windows (WSL)

### 编译和运行

#### 使用CMake (推荐)

```bash
# 创建构建目录
mkdir build && cd build

# 配置项目
cmake ..

# 编译
make -j4

# 运行测试
./bin/test_function_templates
./bin/test_class_templates  
./bin/test_template_metaprogramming
./bin/test_variadic_templates
./bin/test_concepts_examples

# 运行示例
./bin/simple_function_template
./bin/class_template_basics
./bin/metaprogramming_advanced
./bin/sfinae_advanced
./bin/template_performance
```

#### 使用Makefile

```bash
# 编译所有测试
make all

# 运行特定测试
make run_function_tests
make run_class_tests
make run_metaprogramming_tests

# 清理
make clean
```

## 📚 学习路径

### 1. 基础模板 (初学者)
- 开始学习：`examples/basic_examples/simple_function_template.cpp`
- 运行测试：`./bin/test_function_templates`
- 相关文档：`docs/LEARNING_GUIDE.md`

### 2. 类模板 (初级)
- 开始学习：`examples/basic_examples/class_template_basics.cpp`
- 运行测试：`./bin/test_class_templates`

### 3. 模板元编程 (中级)
- 开始学习：`examples/advanced_examples/metaprogramming_advanced.cpp`
- 运行测试：`./bin/test_template_metaprogramming`
- 相关文档：`docs/SFINAE与std_enable_if详解.md`

### 4. 高级技术 (高级)
- SFINAE技术：`examples/advanced_examples/sfinae_advanced.cpp`
- 变参模板：`./bin/test_variadic_templates`
- 性能优化：`examples/performance_tests/template_performance.cpp`

## 🧪 测试覆盖

项目包含全面的测试套件：

- **函数模板测试**: 17个测试用例，覆盖基础到高级功能
- **类模板测试**: 测试类模板、特化、继承等特性
- **元编程测试**: 18个测试用例，88.9%通过率
- **变参模板测试**: 18个测试用例，全部通过
- **概念测试**: 13个测试用例，验证类型约束

运行所有测试：
```bash
cd build
make run_tests  # 或者分别运行各个测试程序
```

## 📖 文档资源

- `docs/LEARNING_GUIDE.md` - 完整学习指南
- `docs/SFINAE与std_enable_if详解.md` - SFINAE技术详解
- `docs/std_string_view详解.md` - string_view使用指南
- `docs/TEST_REPORT.md` - 测试报告和结果分析

## 🔧 技术特性

### 兼容性
- **C++标准**: C++14兼容 (避免C++17特性如折叠表达式)
- **编译器**: GCC, Clang, MSVC
- **平台**: Linux, macOS, Windows

### 代码质量
- 完整的错误处理和边界情况测试
- 详细的代码注释和文档
- 现代C++最佳实践
- 性能优化示例

## 🤝 贡献指南

欢迎贡献代码、报告问题或提出改进建议：

1. Fork本项目
2. 创建特性分支 (`git checkout -b feature/AmazingFeature`)
3. 提交更改 (`git commit -m 'Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 开启Pull Request

## 📄 许可证

本项目采用MIT许可证 - 查看 [LICENSE](LICENSE) 文件了解详情。

## 🎯 学习目标

通过本项目，你将掌握：

- ✅ 函数模板和类模板的基础用法
- ✅ 模板特化和偏特化技术
- ✅ SFINAE和std::enable_if的应用
- ✅ 变参模板和参数包展开
- ✅ 编译时计算和类型操作
- ✅ 模板元编程高级技巧
- ✅ 现代C++模板最佳实践
- ✅ 模板性能优化技术

开始你的C++模板编程之旅吧！🚀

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