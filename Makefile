# C++ 模板编程项目 Makefile

# 编译器设置
CXX = g++
CXXFLAGS = -std=c++14 -Wall -Wextra -O2 -g
INCLUDES = -Iinclude

# 目录设置
SRC_DIR = src
INCLUDE_DIR = include
TEST_DIR = tests
EXAMPLE_DIR = examples
BUILD_DIR = build
BIN_DIR = bin

# 源文件
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
TEST_SOURCES = $(wildcard $(TEST_DIR)/*.cpp)
EXAMPLE_SOURCES = $(wildcard $(EXAMPLE_DIR)/*/*.cpp)

# 目标文件
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)
TEST_OBJECTS = $(TEST_SOURCES:$(TEST_DIR)/%.cpp=$(BUILD_DIR)/tests/%.o)
EXAMPLE_OBJECTS = $(EXAMPLE_SOURCES:$(EXAMPLE_DIR)/%.cpp=$(BUILD_DIR)/examples/%.o)

# 可执行文件
MAIN_TARGET = $(BIN_DIR)/template_demo
TEST_TARGETS = $(TEST_SOURCES:$(TEST_DIR)/%.cpp=$(BIN_DIR)/%)
EXAMPLE_TARGETS = $(EXAMPLE_SOURCES:$(EXAMPLE_DIR)/%.cpp=$(BIN_DIR)/%)

# 默认目标
.PHONY: all clean test examples help

all: $(MAIN_TARGET)

# 创建目录
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)
	mkdir -p $(BUILD_DIR)/tests
	mkdir -p $(BUILD_DIR)/examples/basic_examples
	mkdir -p $(BUILD_DIR)/examples/advanced_examples
	mkdir -p $(BUILD_DIR)/examples/performance_tests

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# 编译主程序
$(MAIN_TARGET): $(OBJECTS) | $(BIN_DIR)
	$(CXX) $(OBJECTS) -o $@

# 编译源文件
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# 编译测试文件
$(BUILD_DIR)/tests/%.o: $(TEST_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# 编译示例文件
$(BUILD_DIR)/examples/%.o: $(EXAMPLE_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# 生成测试可执行文件
$(BIN_DIR)/test_%: $(BUILD_DIR)/tests/test_%.o | $(BIN_DIR)
	$(CXX) $< -o $@

# 生成示例可执行文件
$(BIN_DIR)/%: $(BUILD_DIR)/examples/%.o | $(BIN_DIR)
	$(CXX) $< -o $@

# 编译所有测试
test: $(TEST_TARGETS)
	@echo "=== 运行所有测试 ==="
	@for test in $(TEST_TARGETS); do \
		echo "运行 $$test:"; \
		$$test; \
		echo ""; \
	done

# 编译所有示例
examples: $(EXAMPLE_TARGETS)
	@echo "=== 编译所有示例完成 ==="
	@echo "可执行文件位于 $(BIN_DIR)/ 目录"

# 运行主程序
run: $(MAIN_TARGET)
	./$(MAIN_TARGET)

# 运行特定测试
run-test-%: $(BIN_DIR)/test_%
	./$(BIN_DIR)/test_$*

# 运行特定示例
run-example-%: $(BIN_DIR)/%
	./$(BIN_DIR)/$*

# 清理编译文件
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

# 显示帮助信息
help:
	@echo "可用的make目标:"
	@echo "  all          - 编译主程序"
	@echo "  test         - 编译并运行所有测试"
	@echo "  examples     - 编译所有示例"
	@echo "  run          - 运行主程序"
	@echo "  run-test-X   - 运行特定测试 (例如: make run-test-function_templates)"
	@echo "  run-example-X- 运行特定示例"
	@echo "  clean        - 清理编译文件"
	@echo "  help         - 显示此帮助信息"
	@echo ""
	@echo "编译器: $(CXX)"
	@echo "编译选项: $(CXXFLAGS)"
	@echo "包含目录: $(INCLUDES)"

# 依赖关系
-include $(OBJECTS:.o=.d)
-include $(TEST_OBJECTS:.o=.d)
-include $(EXAMPLE_OBJECTS:.o=.d)

# 生成依赖文件
$(BUILD_DIR)/%.d: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -MM -MT $(@:.d=.o) $< > $@

$(BUILD_DIR)/tests/%.d: $(TEST_DIR)/%.cpp | $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -MM -MT $(@:.d=.o) $< > $@

$(BUILD_DIR)/examples/%.d: $(EXAMPLE_DIR)/%.cpp | $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -MM -MT $(@:.d=.o) $< > $@