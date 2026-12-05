# 1A2B (Bulls and Cows)

[中文](README.md) · [English](README_en.md)

> 终端里玩的 1A2B 猜数字游戏：C++20，零第三方依赖，Windows / Linux / macOS 通用。

玩家要在尽量少的回合内猜出系统随机生成的 4 位数密码。每猜一次，程序用 `xAyB` 的形式告诉你猜对了多少：

- **A**：数字和位置都正确
- **B**：数字正确但位置不对

---

## 目录

- [概述](#概述)
- [快速开始](#快速开始)
- [玩法与操作](#玩法与操作)
- [实现说明](#实现说明)
- [项目结构](#项目结构)
- [构建](#构建)
- [已知问题](#已知问题)
- [贡献指南](#贡献指南)
- [许可证](#许可证)

---

## 概述

1A2B（英文语境下常称 *Bulls and Cows*，规则同 *Mastermind* 的数字版）是一个纯命令行小游戏。程序启动时随机生成一个答案，之后循环接收玩家输入并给出 `xAyB` 反馈，直到玩家猜中 `4A0B` 为止。

示例（答案 `1356`）：

```
====================================
1A2B CLI (input "/help" for help)
====================================
[1] You: 1234 - 1A1B
[2] You: 1356 - 4A0B

====================================
  🎉 恭喜通关！
  答案: 1356
  尝试: 2 次
====================================

按回车键退出...
```

### 特性

- **概率均匀的随机答案**：用 `std::sample` 洗牌式抽样，4 位互不重复，首位不为 0
- **彩色反馈**：A 绿色、B 黄色，通关横幅加粗绿色（ANSI 转义序列）
- **内建帮助页**：输入 `/help` 进入备用屏阅读规则，按 `ESC` 返回，不占用回合
- **跨平台终端控制**：Windows 走 `conio.h`，类 Unix 走 `termios` + `read(2)`
- **零外部依赖**：只用 C++ 标准库
- **开箱即用的构建**：CMake 会把 `Config/` 自动复制到可执行文件旁

---

## 快速开始

```bash
git clone https://github.com/qym81/1A2B.git
cd 1A2B
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/Release/bin/1A2B.exe
```

> 生成器按你的平台替换（VS 用 `"Visual Studio 17 2022"`，Linux/macOS 可省略 `-G`）。
> 详细说明与产物路径规则见[构建](#构建)一节。

---

## 玩法与操作

### 规则

| 项目 | 说明 |
| --- | --- |
| 答案形式 | 4 位数字，**互不重复**，首位不为 0（如 `1056` 合法，`0123` 不会出现） |
| 答案总数 | 9 × 9 × 8 × 7 = **4536** 种 |
| 猜测输入 | 4 位数字，范围 1000–9999，**允许重复数字**（如 `1122` 是合法猜测） |
| 反馈 | `xAyB`：A 为数字与位置都对，B 为数字对但位置不对 |
| 胜负 | 出现 `4A0B` 即通关，回合数不设上限，不会判负 |

完整规则文本见 [`Config/rules.txt`](Config/rules.txt)——它同时就是游戏内 `/help` 显示的内容。

### 操作

| 输入 | 行为 |
| --- | --- |
| `1234` + 回车 | 提交一次猜测 |
| `/help` | 打开规则页（备用屏），按 `ESC` 返回，**不计回合** |
| 非法输入 | 提示"输入无效"，**不计回合** |
| `Ctrl+C` | 强制退出 |

非法输入包括：位数不是 4、含非数字字符、以 0 开头（如 `0999`）。

---

## 实现说明

单文件实现（[`main.cpp`](main.cpp)，约 200 行），核心逻辑分四块。

### 1. 答案生成：`generateNum()`

```cpp
std::sample(pool.begin() + 1, pool.end(), res.begin(), 1, gen);   // 先从 1-9 抽首位
std::swap(pool[0], *it);                                          // 把首位换到 pool[0]
std::sample(pool.begin() + 1, pool.end(), res.begin() + 1, 3, gen); // 再从剩余 9 位抽 3 个
```

关键点是**首位单独抽取**：先在 `1..9` 中取一位放进 `res[0]`，把它与 `pool[0]`（即数字 0）交换，再从未碰过的 `pool[1..9]` 中抽剩下的 3 位。这样既保证了首位不为 0，又保证了 4 位互不重复，而且各答案等概率。随机源是 `std::random_device` 播种的 `std::mt19937`。

### 2. 反馈计算：A 与 B 各算各的

```cpp
// 第一遍：位置相同且数字相同 -> A；否则把数字分别记进两边计数器
for (size_t i = 0; i < 4; i++) {
    if (inputArr[i] == target[i]) A++;
    else { ++cntA[inputArr[i]]; ++cntB[target[i]]; }
}
// 第二遍：每张牌取 min，得到"数字对但位置不对"的数量
for (size_t i = 0; i < 10; i++) B += std::min(cntA[i], cntB[i]);
```

**必须先把 A 的位置排除掉再数 B**，否则同时出现在正确位置上的数字会被重复计入 B。这也是 1A2B 判定最常见的一处坑。计数用 `int[10]` 而非哈希表，查表是 O(1)；整体复杂度 O(4 + 10)，与回合数无关。

### 3. 终端表现

- **颜色**：`Color` 命名空间里四个 `constexpr const char*`，分别对应 ANSI 绿 / 黄 / 加粗 / 复位。
- **帮助页**：进入备用屏（`\033[?1049h`）→ 打印 `Config/rules.txt` → 等待 `ESC` → 退出备用屏（`\033[?1049l`），返回后游戏画面原样恢复。
- **等待 ESC**：Windows 用 `_getch()` 阻塞读键；类 Unix 用 `termios` 关掉 `ICANON | ECHO` 后 `read()` 单字节，退出前恢复原终端属性。

### 4. 输入校验

先看 token 长度是否为 4、是否全为数字，再转 `int` 检查 `1000 <= x <= 9999`。两道检查合起来同时挡住了 `0999`、`12a4`、`12345` 和 `abc`。回合计数器 `attempts` 只在通过校验后自增，所以乱输入不扣回合。

### 构建期行为（`CMakeLists.txt`）

- C++20，`CXX_EXTENSIONS OFF`，不依赖编译器扩展
- 产物统一输出到 `build/<配置>/bin`（详见下一节）
- Windows 定义 `WIN32_LEAN_AND_MEAN` / `NOMINMAX` / `_CRT_SECURE_NO_WARNINGS`，Apple 定义 `_DARWIN_C_SOURCE`，其他 Unix 定义 `_GNU_SOURCE`
- MinGW 下追加 `-static-libgcc -static-libstdc++ -static`，产物**不依赖任何 MinGW 运行时 DLL**
- `POST_BUILD` 步骤把 `Config/` 整个目录复制到可执行文件旁，保证 `rules.txt` 就位

---

## 项目结构

```
1A2B/
├── main.cpp            # 全部游戏逻辑（单文件）
├── CMakeLists.txt      # 构建、平台宏、静态链接、Config 复制
├── Config/
│   └── rules.txt       # 规则文本，同时是 /help 的数据源
├── README.md           # 中文说明（本文件）
├── README_en.md        # 英文说明
├── LICENSE             # MIT
└── .gitignore          # 忽略 build/、out/、bin/、.vscode/、*.exe 等
```

仓库里另有一个未被跟踪的 `.vscode/tasks.json`，提供默认构建任务（调用 MinGW 的 cmake 构建 `1A2B` 目标），因为被 `.gitignore` 忽略，属于本地开发配置。

---

## 构建

### 前置要求

| 依赖 | 版本要求 | 说明 |
| --- | --- | --- |
| CMake | 3.16+（`cmake_minimum_required` 上限写至 4.0） | 实测 4.4.2 |
| C++ 编译器 | 支持 C++20 | 实测 MinGW-w64 g++ 16.2.0（UCRT, posix, SEH） |
| 终端 | 支持 ANSI 转义序列 | 颜色与备用屏依赖它 |

MSVC 通过 `CMP0141` 策略启用 EditAndContinue 调试信息格式，`CMakeLists.txt` 中已有相应处理。

### 方式一：CMake（推荐）

```bash
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Visual Studio 生成器（多配置，不需要 `CMAKE_BUILD_TYPE`）：

```bash
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

Linux / macOS：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

### 产物在哪：一条规则讲清

输出目录被固定为 `build/$<CONFIG>/bin`，所以：

| 生成器 | 是否设 `CMAKE_BUILD_TYPE` | 可执行文件路径 |
| --- | --- | --- |
| MinGW Makefiles / Ninja / Unix Makefiles | 设了（如 `Release`） | `build/Release/bin/1A2B.exe` |
| MinGW Makefiles / Ninja / Unix Makefiles | 没设 | `build/bin/1A2B.exe` |
| Visual Studio（多配置） | 不适用 | `build/<Configuration>/bin/1A2B.exe` |

即：`$<CONFIG>` 为空时中间那层目录就不存在。`Config/` 会被复制到同一目录下，所以直接在那里运行 `/help` 也能读到规则。

### 方式二：手工编译（不推荐，仅用于快速验证）

```bash
g++ -std=c++20 -O2 main.cpp -o 1A2B.exe
```

此时 `CMakeLists.txt` 里的 `-static` 不生效，产物**依赖 `libstdc++-6.dll` 与 `libgcc_s_seh-1.dll`**（本机 `objdump -p` 实测），分发时需要一并带上，或自行补 `-static`。另外 `Config/` 不会被复制，`/help` 会因找不到文件而报错。

### 运行

```bash
# Windows
.\build\Release\bin\1A2B.exe

# Linux / macOS
./build/Release/bin/1A2B
```

**注意**：`Config/rules.txt` 是以**相对当前工作目录**的路径打开的，不是相对可执行文件。从别的目录启动时游戏本身正常，但 `/help` 会提示"无法打开文件"。解决办法是从项目根目录启动，或把 `Config/` 复制到当前目录。
=======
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

- 提交 [Issue](https://github.com/qym81/1A2B/issues)
- 发送邮件至 qym20130801@outlook.com

---

## 已知问题

1. **输入流到达 EOF 后会死循环（高优先级）**
   `std::cin >> token` 在 EOF 时持续失败，代码 `clear()` 后 `ignore()` 已无可忽略的内容，于是每轮都打印"输入无效"并立即重试。实测把标准输入接成空管道（`"" | 1A2B.exe`）时，输出在数秒内堆积近 9000 行且不停止。影响重定向输入的脚本化用法；交互式使用不受影响。
   修复思路：在 `if (!(std::cin >> token))` 分支里判断 `std::cin.eof()`，是 EOF 则直接退出。

2. **规则文件路径依赖工作目录**
   见上一节"运行"。把 `PrintHelp()` 里的 `"Config/rules.txt"` 改为基于可执行文件路径解析（如 `std::filesystem` + argv[0]）即可根治。

3. **输出被重定向时中文乱码**
   Windows 下程序启动即执行 `chcp 65001` 切到 UTF-8，但这只影响控制台代码页；把 stdout 重定向到文件或管道时，中文按 OEM 代码页写出，表现为 `杈撳叆鏃犳晥`。终端里正常显示，重定向场景需要自行转码。

4. **备用屏依赖 ANSI 支持**
   `/help` 使用 `\033[?1049h` 切屏。在支持 ANSI 的终端（Windows Terminal、MinGW bash 等）中正常；在不支持的旧终端里，转义序列会以字面量出现或屏幕错乱。重定向输出时同理，转义码会直接写进文件。**该场景未做矩阵式验证**，仅记录机制。

5. **`/help` 期间按 `Ctrl+C` 不会恢复终端**
   程序没有安装信号处理，备用屏的退出只在正常返回路径执行。此时终端可能停留在备用屏或未恢复的行输入模式，执行 `reset` 或重开终端即可恢复（后者由代码推断，未逐一实测）。

6. **手工编译的产物不易分发**
   见"方式二"。用 CMake + MinGW 构建则自带静态运行时，单文件即可拷走。

7. **没有自动化测试与 CI**
   当前验证完全靠手工跑局；`CMakeLists.txt` 里也没有 `enable_testing()` / CTest 配置。

---

## 贡献指南

仓库：<https://github.com/qym81/1A2B>

### 提交改动

1. Fork 并克隆仓库
2. 从 `main` 切出分支：`git checkout -b fix/eof-loop`
3. 提交：`git commit -m "fix: exit on EOF instead of spinning"`
4. 推送并发起 Pull Request，说明**动机**、**改动点**和**复现/验证步骤**

### 提交前自查

- [ ] 至少用一种生成器构建通过（MinGW Makefiles 或 Visual Studio），无新增警告
- [ ] 完整跑通一局：非法输入 → 有效猜测 → `/help` 与 `ESC` 往返 → 通关画面 → 回车退出
- [ ] 若改了反馈算法，用已知答案手算校验 `xAyB`（尤其 B 的重复计数）
- [ ] 若改了 `Config/rules.txt`，确认游戏内 `/help` 排版仍是等宽对齐
- [ ] 不引入第三方依赖，保持 C++20 标准库单文件可编译

### 代码风格

- C++20，禁用编译器扩展（与 `CXX_EXTENSIONS OFF` 一致）
- 4 空格缩进，大括号另起一行（与现有代码一致）
- 面向玩家的文案用中文，代码注释保持简短
- 新增逻辑尽量落在具名函数里，`main()` 保持流程清晰

### 适合上手的改进方向

- [ ] 修掉 EOF 死循环，支持脚本化输入与 `--seed` 复现
- [ ] 用 `std::filesystem` 定位 `Config/`，解除对工作目录的依赖
- [ ] 抽出 `judge(guess, answer) -> (A, B)` 纯函数，配套 CTest 单元测试
- [ ] 难度选项：位数、是否允许重复、是否允许首位为 0
- [ ] 保存对局记录与最少回合统计
- [ ] 可选的非交互模式（`--play 1234` 一次性判定），便于自动化验证

---

## 许可证

本项目采用 [MIT 许可证](LICENSE)。

```
MIT License

Copyright (c) 2026 qym81

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

---

## 致谢

- 玩法源自经典的 *Bulls and Cows* / *Mastermind* 数字版
- 备用屏与配色使用 ANSI 转义序列（ECMA-48）
- 构建脚本基于 CMake 官方文档的 `POST_BUILD` 与 `CMP0141` 用法
