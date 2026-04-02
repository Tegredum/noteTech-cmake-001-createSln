# 使用 CMake 生成 Visual Studio 项目工程文件

encoding: utf-8
Response provided by Anthropic
Modified by Tegredum

## 一、整体概念

CMake 是一个**跨平台的构建系统生成器**。它本身不编译代码，而是根据 `CMakeLists.txt` 配置文件，生成特定平台的构建文件——在 Windows 上，就是 Visual Studio 的 `.sln`（解决方案）和 `.vcxproj`（项目）文件。

```text
CMakeLists.txt  ──→  CMake  ──→  .sln / .vcxproj（Visual Studio 工程）
                                   ──→  Makefile（Linux/macOS）
                                   ──→  Ninja build files
                                   ──→  ...
```

---

## 二、完整示例

### 1. 创建项目目录结构

```text
MyProject/
├── CMakeLists.txt          # CMake 配置文件（核心）
├── include/
│   └── calculator.h        # 头文件
└── src/
    ├── calculator.cpp       # 实现文件
    └── main.cpp             # 程序入口
```

### 2. 编写源代码

**`include/calculator.h`**

```cpp
#ifndef CALCULATOR_H
#define CALCULATOR_H

class Calculator {
public:
    static int add(int a, int b);
    static int subtract(int a, int b);
    static int multiply(int a, int b);
    static double divide(int a, int b);
};

#endif // CALCULATOR_H
```

**`src/calculator.cpp`**

```cpp
#include "calculator.h"
#include <stdexcept>

int Calculator::add(int a, int b) {
    return a + b;
}

int Calculator::subtract(int a, int b) {
    return a - b;
}

int Calculator::multiply(int a, int b) {
    return a * b;
}

double Calculator::divide(int a, int b) {
    if (b == 0) {
        throw std::runtime_error("Division by zero!");
    }
    return static_cast<double>(a) / b;
}
```

**`src/main.cpp`**

```cpp
#include <iostream>
#include "calculator.h"

int main() {
    std::cout << "===== Calculator Demo =====" << std::endl;
    std::cout << "10 + 3 = " << Calculator::add(10, 3)      << std::endl;
    std::cout << "10 - 3 = " << Calculator::subtract(10, 3) << std::endl;
    std::cout << "10 * 3 = " << Calculator::multiply(10, 3) << std::endl;
    std::cout << "10 / 3 = " << Calculator::divide(10, 3)   << std::endl;
    return 0;
}
```

### 3. 编写 CMakeLists.txt（核心文件）

```cmake
# ============================================================
# 1) 指定 CMake 最低版本要求
# ============================================================
cmake_minimum_required(VERSION 3.15)

# ============================================================
# 2) 定义项目名称、版本号和使用的语言
#    - 这一步会在生成的 .sln 中体现为解决方案名称
# ============================================================
project(MyCalculator VERSION 1.0.0 LANGUAGES CXX)

# ============================================================
# 3) 设置 C++ 标准
#    - CMAKE_CXX_STANDARD:       使用 C++17
#    - CMAKE_CXX_STANDARD_REQUIRED: 强制要求，不满足则报错
#    - CMAKE_CXX_EXTENSIONS:     关闭编译器扩展（如 GNU 扩展）
# ============================================================
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ============================================================
# 4) 收集源文件
#    - 这里显式列出所有 .cpp 文件（推荐做法）
#    - 也可以用 file(GLOB ...) 自动搜索，但不推荐
# ============================================================
set(SOURCES
    src/main.cpp
    src/calculator.cpp
)

set(HEADERS
    include/calculator.h
)

# ============================================================
# 5) 定义可执行目标
#    - 这会在 Visual Studio 中生成一个"项目"(Project)
#    - HEADERS 加入只是为了在 VS 中可以看到头文件，不影响编译
# ============================================================
add_executable(MyCalculator ${SOURCES} ${HEADERS})

# ============================================================
# 6) 设置头文件搜索路径
#    - 这样源文件中 #include "calculator.h" 才能找到
# ============================================================
target_include_directories(MyCalculator PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

# ============================================================
# 7)（可选）设置 Visual Studio 中的文件夹分组
#    - 让 .h 和 .cpp 在解决方案资源管理器中分开显示
# ============================================================
source_group("Header Files" FILES ${HEADERS})
source_group("Source Files" FILES ${SOURCES})

# ============================================================
# 8)（可选）设置 Visual Studio 的启动项目
#    - 打开 .sln 后默认选中的项目就是 MyCalculator
# ============================================================
set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY
    VS_STARTUP_PROJECT MyCalculator
)
```

---

## 三、生成 Visual Studio 工程（关键步骤）

### 方法 A：命令行操作（推荐学习）

打开 **命令提示符** 或 **PowerShell**，进入项目根目录：

```bash
cd path/to/MyProject
```

#### 步骤 1：创建构建目录（Out-of-Source Build）

```bash
mkdir build
cd build
```

> **为什么要创建 `build` 目录？**
> 这是"外部构建"（out-of-source build），所有生成的文件都在 `build/` 下，不会污染源码目录。删除 `build/` 即可完全清理。

#### 步骤 2：运行 CMake 生成 VS 工程

```bash
cmake .. -G "Visual Studio 17 2022" -A x64
```

**参数详解：**

| 参数 | 含义 |
| ------ | ------ |
| `..` | 指向上级目录（`CMakeLists.txt` 所在位置） |
| `-G "Visual Studio 17 2022"` | 指定生成器（Generator），即生成哪个版本的 VS 工程 |
| `-A x64` | 指定目标平台架构为 64 位 |

**常用生成器对照表：**

| Visual Studio 版本 | Generator 名称 |
| --- | --- |
| VS 2022 | `"Visual Studio 17 2022"` |
| VS 2019 | `"Visual Studio 16 2019"` |
| VS 2017 | `"Visual Studio 15 2017"` |

#### 步骤 3：查看生成结果

```text
build/
├── MyCalculator.sln              ← 解决方案文件（双击打开 VS）
├── MyCalculator.vcxproj          ← 项目文件
├── MyCalculator.vcxproj.filters  ← 文件筛选器（VS 中的文件夹分组）
├── CMakeCache.txt                ← CMake 缓存
├── CMakeFiles/                   ← CMake 内部文件
├── ALL_BUILD.vcxproj             ← 构建所有目标的辅助项目
└── ZERO_CHECK.vcxproj            ← 自动检测 CMake 变更的辅助项目
```

#### 步骤 4：打开工程

```bash
# 方式一：直接用命令打开
start MyCalculator.sln

# 方式二：资源管理器中双击 MyCalculator.sln
```

#### 步骤 5（可选）：也可以直接在命令行编译

```bash
cmake --build . --config Release
```

---

### 方法 B：使用 CMake GUI

如果不习惯命令行，可以使用图形界面：

```text
┌─────────────────────────────────────────────────┐
│              CMake (cmake-gui)                   │
├─────────────────────────────────────────────────┤
│                                                  │
│  Where is the source code:                       │
│  ┌─────────────────────────────────────┐         │
│  │ C:/Users/you/MyProject              │ Browse  │ ← 源码目录
│  └─────────────────────────────────────┘         │
│                                                  │
│  Where to build the binaries:                    │
│  ┌─────────────────────────────────────┐         │
│  │ C:/Users/you/MyProject/build        │ Browse  │ ← 构建目录
│  └─────────────────────────────────────┘         │
│                                                  │
│  ┌─────────────┐  ┌──────────┐                   │
│  │  Configure  │  │ Generate │                   │
│  └─────────────┘  └──────────┘                   │
│                                                  │
│  1. 点击 Configure → 选择 Visual Studio 17 2022  │
│     → 选择 x64 → Finish                         │
│  2. 点击 Generate → 生成 .sln                    │
│  3. 点击 Open Project → 自动打开 VS              │
│                                                  │
└─────────────────────────────────────────────────┘
```

---

### 方法 C：直接用 Visual Studio 打开 CMakeLists.txt

Visual Studio 2017+ 内置了 CMake 支持：

```text
Visual Studio → 文件 → 打开 → CMake...
                              → 选择 CMakeLists.txt
```

VS 会自动调用 CMake 进行配置，无需手动生成 `.sln`。

---

## 四、在 Visual Studio 中的效果

打开 `.sln` 后，你会在**解决方案资源管理器**中看到：

```text
解决方案 'MyCalculator' (3 个项目)
│
├── ALL_BUILD              ← 辅助项目：构建所有目标
│
├── MyCalculator (启动项目) ← 你的主项目 ★
│   ├── Header Files/
│   │   └── calculator.h
│   ├── Source Files/
│   │   ├── calculator.cpp
│   │   └── main.cpp
│   └── CMakeLists.txt
│
└── ZERO_CHECK             ← 辅助项目：自动重新运行 CMake
```

- 按 **F5** 即可编译运行
- 按 **Ctrl+F5** 运行但不调试

**预期输出：**

```bash
===== Calculator Demo =====
10 + 3 = 13
10 - 3 = 7
10 * 3 = 30
10 / 3 = 3.33333
```

---

## 五、进阶：多目标项目示例

一个更实际的项目可能包含**静态库 + 可执行文件 + 测试**：

```cmake
cmake_minimum_required(VERSION 3.15)
project(AdvancedProject VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── 静态库 ──────────────────────────────────
add_library(CalcLib STATIC
    src/calculator.cpp
    include/calculator.h
)
target_include_directories(CalcLib PUBLIC include)

# ── 主程序（链接静态库）─────────────────────
add_executable(MainApp src/main.cpp)
target_link_libraries(MainApp PRIVATE CalcLib)

# ── 测试程序（链接静态库）─────────────────────
add_executable(TestApp tests/test_main.cpp)
target_link_libraries(TestApp PRIVATE CalcLib)

# ── VS 中的文件夹组织 ──────────────────────
set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT MainApp)

# 在 VS 解决方案中将项目分文件夹显示
set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set_target_properties(CalcLib  PROPERTIES FOLDER "Libraries")
set_target_properties(MainApp  PROPERTIES FOLDER "Applications")
set_target_properties(TestApp  PROPERTIES FOLDER "Tests")
```

在 VS 中的效果：

```text
解决方案 'AdvancedProject'
├── Applications/
│   └── MainApp ★
├── Libraries/
│   └── CalcLib
├── Tests/
│   └── TestApp
├── ALL_BUILD
└── ZERO_CHECK
```

---

## 六、常见问题速查

| 问题 | 解决方案 |
| --- | --- |
| 不知道该用哪个 Generator | 运行 `cmake --help`，底部会列出所有可用的 Generator |
| 想切换 Debug/Release | VS 中直接在工具栏切换；命令行用 `--config Debug/Release` |
| 修改了 CMakeLists.txt 后怎么办 | VS 中 `ZERO_CHECK` 会自动检测并重新生成；也可在 build 目录重新运行 `cmake ..` |
| 想清除所有生成文件 | 直接删除整个 `build/` 目录即可 |
| 生成 32 位项目 | `-A Win32` 替代 `-A x64` |

---

## 七、流程总结

```text
  编写源码 + CMakeLists.txt
            │
            ▼
     mkdir build && cd build
            │
            ▼
  cmake .. -G "Visual Studio 17 2022" -A x64
            │
            ▼
     生成 .sln + .vcxproj 文件
            │
            ▼
  ┌─────────┴──────────┐
  │                     │
  ▼                     ▼
双击 .sln            cmake --build .
用 VS 打开             命令行编译
按 F5 运行
```

这就是用 CMake 生成 Visual Studio 项目的完整流程。核心就是**一个 `CMakeLists.txt` + 一条 `cmake` 命令**，即可得到完整的 VS 解决方案。
