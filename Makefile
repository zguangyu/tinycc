# TinyCC - 简单 Makefile (WSL + g++)

TARGET   := tinycc
SRC_DIR  := src
BUILD_DIR := build

CXX      ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g -O0
CPPFLAGS := -I$(SRC_DIR)
LDFLAGS  :=

# 自动收集所有源文件
SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: all
	./$(TARGET) $(file)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

-include $(DEPS)
