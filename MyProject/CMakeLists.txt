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
