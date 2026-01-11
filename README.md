# 依赖分析测试项目

本项目用于测试和演示C语言程序与共享库之间的依赖关系，提供了一个完整的依赖分析测试环境。

## 项目概述

该项目包含：
- **5个共享库**：libp1.so ~ libp5.so
- **5个可执行程序**：prog_p1 ~ prog_p5
- 每个库实现10个函数（f_libpX_1 ~ f_libpX_10）
- 复杂的库间依赖关系和程序依赖关系

## 项目结构

```
dep_ana_data/
├── libs/                    # 共享库源码目录
│   ├── libp1/              # 库1：依赖 libp3 & libp5
│   │   ├── libp1.h
│   │   └── libp1.c
│   ├── libp2/              # 库2：依赖 libp4
│   │   ├── libp2.h
│   │   └── libp2.c
│   ├── libp3/              # 库3：基础库（无依赖）
│   │   ├── libp3.h
│   │   └── libp3.c
│   ├── libp4/              # 库4：基础库（无依赖）
│   │   ├── libp4.h
│   │   └── libp4.c
│   └── libp5/              # 库5：基础库（无依赖）
│       ├── libp5.h
│       └── libp5.c
├── programs/                # 可执行程序源码目录
│   ├── p1.c                # 依赖：libp1
│   ├── p2.c                # 依赖：libp1 & libp2
│   ├── p3.c                # 依赖：libp1 & libp2 & libp3
│   ├── p4.c                # 依赖：libp1 & libp2 & libp3 & libp4
│   └── p5.c                # 依赖：libp1 & libp2 & libp3 & libp4 & libp5
├── out/                     # 构建输出目录
│   ├── libp1.so ~ libp5.so # 共享库文件
│   └── prog_p1 ~ prog_p5   # 可执行程序
├── build/                   # CMake构建目录
├── CMakeLists.txt          # CMake配置文件
├── build.sh                # 便捷构建脚本
└── README.md               # 本文档
```

## 依赖关系

### 库间依赖关系

```
libp1 ──→ libp3 (调用 f_libp3_1, f_libp3_2, f_libp3_5, f_libp3_10)
      └─→ libp5 (调用 f_libp5_1, f_libp5_3, f_libp5_7, f_libp5_8, f_libp5_10)

libp2 ──→ libp4 (调用 f_libp4_1, f_libp4_2, f_libp4_5, f_libp4_6, f_libp4_7, f_libp4_9)

libp3 (基础库，无依赖)
libp4 (基础库，无依赖)
libp5 (基础库，无依赖)
```

### 程序依赖关系

```
prog_p1 ──→ libp1
         └─→ libp3 (传递依赖)
         └─→ libp5 (传递依赖)

prog_p2 ──→ libp1
         ├─→ libp2
         ├─→ libp3 (传递依赖)
         ├─→ libp4 (传递依赖)
         └─→ libp5 (传递依赖)

prog_p3 ──→ libp1
         ├─→ libp2
         ├─→ libp3
         ├─→ libp4 (传递依赖)
         └─→ libp5 (传递依赖)

prog_p4 ──→ libp1
         ├─→ libp2
         ├─→ libp3
         ├─→ libp4
         └─→ libp5 (传递依赖)

prog_p5 ──→ libp1
         ├─→ libp2
         ├─→ libp3
         ├─→ libp4
         └─→ libp5
```

## 构建方法

### 前置要求

- GCC编译器
- CMake (版本 3.10 或更高)

### 使用build.sh脚本（推荐）

```bash
./build.sh
```

### 手动使用CMake

```bash
# 创建构建目录
mkdir -p build
cd build

# 配置项目
cmake ..

# 编译项目
cmake --build .

# 返回项目根目录
cd ..
```

### 清理并重新构建

```bash
rm -rf build out
./build.sh
```

## 运行程序

构建完成后，所有二进制文件位于 `out/` 目录：

```bash
# 运行单个程序
./out/prog_p1
./out/prog_p2
./out/prog_p3
./out/prog_p4
./out/prog_p5
```

### 示例输出

**prog_p1**:
```
=== Program p1 starting ===
libp1: f_libp1_1 called
libp1: f_libp1_2 called, calling libp3 functions
libp3: f_libp3_1 called
libp3: f_libp3_2 called
libp1: f_libp1_5 called
=== Program p1 finished ===
```

**prog_p5**:
```
=== Program p5 starting ===
libp1: f_libp1_8 called, calling libp5 functions
libp5: f_libp5_7 called
libp5: f_libp5_8 called
libp1: f_libp1_10 called, calling libp3 and libp5 functions
libp3: f_libp3_10 called
libp5: f_libp5_10 called
libp2: f_libp2_9 called, calling libp4 functions
libp4: f_libp4_9 called
libp3: f_libp3_9 called
libp4: f_libp4_10 called
libp5: f_libp5_5 called
=== Program p5 finished ===
```

## 依赖分析

### 查看程序依赖

使用 `ldd` 命令查看可执行程序的依赖关系：

```bash
ldd out/prog_p1
ldd out/prog_p5
```

**prog_p1 依赖输出示例**:
```
libp1.so => /home/gsh/cc_code/dep_ana_data/out/libp1.so
libp3.so => /home/gsh/cc_code/dep_ana_data/out/libp3.so
libp5.so => /home/gsh/cc_code/dep_ana_data/out/libp5.so
```

### 查看库依赖

查看共享库之间的依赖关系：

```bash
ldd out/libp1.so
ldd out/libp2.so
```

**libp1.so 依赖输出示例**:
```
libp3.so => /home/gsh/cc_code/dep_ana_data/out/libp3.so
libp5.so => /home/gsh/cc_code/dep_ana_data/out/libp5.so
```

## 技术细节

### 函数命名规范

每个库实现10个函数，命名格式为 `f_libpX_Y`：
- **X**：库序号（1-5）
- **Y**：函数序号（1-10）

例如：
- libp1: `f_libp1_1()`, `f_libp1_2()`, ..., `f_libp1_10()`
- libp2: `f_libp2_1()`, `f_libp2_2()`, ..., `f_libp2_10()`

### 链接方式

所有依赖采用**隐式链接**方式（编译时链接），而非动态加载（dlopen）。

### RPATH设置

CMake配置中设置了RPATH，使可执行程序能够在 `out/` 目录中找到所需的共享库：

```cmake
set_target_properties(prog_p1 prog_p2 prog_p3 prog_p4 prog_p5 PROPERTIES
    INSTALL_RPATH "${CMAKE_SOURCE_DIR}/out"
    BUILD_WITH_INSTALL_RPATH TRUE
)
```

### 构建顺序

CMake自动处理构建顺序：
1. 首先构建基础库：libp3, libp4, libp5
2. 然后构建依赖库：libp1（依赖libp3, libp5）, libp2（依赖libp4）
3. 最后构建可执行程序

## 测试用途

本项目可用于：
- **依赖分析工具测试**：测试各种依赖分析工具的准确性
- **构建系统学习**：学习CMake构建系统和共享库链接
- **链接器行为研究**：研究动态链接器的加载和符号解析过程
- **依赖管理研究**：研究复杂依赖关系的管理方法

## CMake配置说明

主要的CMake配置要点（CMakeLists.txt）：

```cmake
# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/out)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/out)

# 创建共享库
add_library(p3 SHARED libs/libp3/libp3.c)

# 建立库依赖关系
add_library(p1 SHARED libs/libp1/libp1.c)
target_link_libraries(p1 p3 p5)

# 创建可执行程序并链接库
add_executable(prog_p1 programs/p1.c)
target_link_libraries(prog_p1 p1)
```

## 许可证

本项目仅用于测试和学习目的。

## 作者

由 Claude Code 自动生成
