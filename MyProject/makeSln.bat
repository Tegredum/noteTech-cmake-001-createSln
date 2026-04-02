:: encoding: utf-8
:: author: Tegredum
:: 自动执行 CMake 并生成 Visual Studio 工程文件

:: 步骤 1：创建构建目录（Out-of-Source Build）
mkdir build
cd build

:: 步骤 2：运行 CMake 生成 VS 工程
cmake .. -G "Visual Studio 17 2022" -A x64
