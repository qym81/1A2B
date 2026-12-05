# 1A2B(Bulls and Cows) CLI

[English](README_en.md)    [中文](README.md)

一个用 C++20 编写的命令行版 1A2B 猜数字游戏（类似 Mastermind）。

## 概述

1A2B 是一个经典的猜数字游戏。系统随机生成一个 4 位密码（不含重复数字，首位不为 0），玩家需要在尽量少的回合内猜出这个密码。

游戏通过 "xAyB" 的形式给出反馈：
- **A**：数字与位置都正确
- **B**：数字正确但位置不对

### 游戏特点

- 🎨 彩色终端输出（绿色表示 A，黄色表示 B）
- 📖 内置帮助系统（输入 `/help` 查看规则）
- 🖥️ 跨平台支持（Windows / Linux / macOS）
- ⚡ 使用 C++20 标准
- 🔧 CMake 构建系统
- 📦 自动复制配置文件

## 实现细节

### 核心功能

- **随机数生成**：使用 `std::mt19937` 和 `std::sample` 生成 4 位不重复数字
- **答案空间**：从 1000-9999 中生成首位不为 0 且不重复的 4 位数字（共 4536 种可能）
- **输入验证**：检查输入是否为 4 位数字，首位不为 0
- **反馈计算**：精确计算 A 和 B 的数量
  - 遍历每个位置，相同位置且相同数字计为 A
  - 使用计数数组统计每个数字的出现次数，计算 B

### 技术栈

- **语言**：C++20
- **构建系统**：CMake 3.16+
- **平台特性**：
  - Windows：使用 `conio.h` 和 `chcp 65001` 支持中文
  - Unix/Linux/macOS：使用 `termios` 实现终端控制
- **依赖库**：仅使用标准库（`<iostream>`, `<random>`, `<algorithm>`, `<fstream>` 等）

### 文件结构

```
1A2B/
├── CMakeLists.txt          # CMake 构建配置
├── main.cpp                # 主程序源码
├── Config/
│   └── rules.txt           # 游戏规则说明
└── README.md               # 项目说明文档
```

## 构建方法

### 前置要求

- CMake 3.16 或更高版本
- C++20 支持的编译器（GCC 10+, Clang 10+, MSVC 2019+）
- Windows 用户建议安装 Visual Studio 2019 或更高版本

### 构建步骤

#### 1. 使用 CMake（推荐）

```bash
# 创建构建目录
mkdir build
cd build

# 生成构建文件（Windows）
cmake .. -G "Visual Studio 16 2019" -A x64

# 或使用 MinGW（Windows）
cmake .. -G "MinGW Makefiles"

# 或使用 Unix Makefiles（Linux/macOS）
cmake .. -G "Unix Makefiles"

# 编译
cmake --build . --config Debug    # Debug 模式
cmake --build . --config Release  # Release 模式
```

#### 2. 使用 MSVC 直接编译（Windows）

```cmd
cl /EHsc /std:c++20 /O2 main.cpp /Fe:1A2B.exe
```

#### 3. 使用 MinGW（Windows）

```bash
g++ -std=c++20 -O2 main.cpp -o 1A2B.exe
```

### 运行游戏

构建完成后，可执行文件位于：
- Windows：`build/Debug/1A2B.exe` 或 `build/Release/1A2B.exe`
- Linux/macOS：`build/1A2B`

```bash
# Windows
.\1A2B.exe

# Linux/macOS
./1A2B
```

首次运行时，程序会自动将 `Config` 目录复制到可执行文件所在目录。

## 已知问题

1. **Windows 中文编码**：在某些终端环境下，中文可能显示为乱码。建议使用 Windows Terminal 或支持 UTF-8 的终端。

2. **输入缓冲**：在 Unix 系统上使用 `Ctrl+C` 强制退出后，可能需要手动清除输入缓冲区。

3. **全屏模式**：在 Windows 上，按 ESC 返回主界面时，终端可能不会完全恢复到正常状态（取决于终端模拟器）。

4. **并发访问**：Config/rules.txt 文件在多线程环境下可能存在竞态条件（当前版本为单线程程序，不受影响）。

## 贡献指南

欢迎提交 Issue 和 Pull Request！

### 开发流程

1. Fork 本项目
2. 创建特性分支（`git checkout -b feature/AmazingFeature`）
3. 提交更改（`git commit -m 'Add some AmazingFeature'`）
4. 推送到分支（`git push origin feature/AmazingFeature`）
5. 开启 Pull Request

### 代码规范

- 使用 C++20 标准
- 遵循 Google C++ Style Guide
- 添加必要的注释
- 更新相关文档

### 建议的改进方向

- [ ] 添加网络对战模式
- [ ] 支持自定义难度（数字重复、位数等）
- [ ] 添加游戏历史记录功能
- [ ] 支持更多终端主题
- [ ] 添加单元测试
- [ ] 优化移动端终端兼容性

## 许可证

本项目采用 MIT 许可证 - 详见 [LICENSE](LICENSE) 文件。

## 致谢

- 1A2B 游戏规则参考自经典的数字猜谜游戏
- CMake 构建系统参考自 CMake 官方文档
- 终端颜色代码参考自 ANSI escape codes 规范

## 联系方式

如有问题或建议，请通过以下方式联系：

- 提交 [Issue](https://github.com/yourusername/1A2B/issues)
- 发送邮件至 your.email@example.com

---

**祝你玩得开心！🎉**
