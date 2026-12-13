# AqueCore

[中文](#中文) | [English](#english)

## 中文

AqueCore 是一个面向 Windows 的小型 C++20 游戏引擎沙盒项目。仓库中包含引擎运行时代码 `AqueCore`，以及示例客户端应用 `Sandbox`。

引擎的中长期开发路线见 [docs/ENGINE_ROADMAP.md](docs/ENGINE_ROADMAP.md)。

### 环境要求

- Windows
- Visual Studio 2026，安装 C++ 桌面开发工具
- CMake 3.24 或更高版本（`vs2026` 预设使用 Visual Studio 18 生成器，需使用 Visual Studio 2026 自带的 CMake 4.x；命令行使用时需确保 `cmake` 在 `PATH` 中）
- 支持 submodule 的 Git

如果命令行找不到 `cmake`，可以使用 Visual Studio 安装目录下的
`Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe`，或单独安装 CMake 并加入 `PATH`。

### 初始化

克隆仓库后，先初始化第三方依赖：

```bat
git submodule update --init --recursive
```

第三方依赖以 Git submodule 的形式存放在 `AqueCore/vendor` 下：

- GLFW（submodule）
- spdlog（submodule）
- Dear ImGui（submodule）
- glad（直接提交在 `AqueCore/vendor/glad`）

如果依赖目录为空，CMake 配置时会直接报错并提示执行上面的命令。

### 生成与构建

#### 使用 Visual Studio

在 Visual Studio 中选择 **文件 → 打开 → 文件夹**，打开仓库根目录。Visual Studio 会自动读取 `CMakePresets.json` 中的 `vs2026` 预设，选择 `Debug` 或 `Release` 配置后即可生成并构建。

启动项目已经设置为 `Sandbox`。

#### 使用命令行

在 “Developer PowerShell for VS 2026” 中运行：

```bat
cmake --preset vs2026
cmake --build --preset debug
```

Release 构建：

```bat
cmake --build --preset release
```

不使用预设时也可以直接指定生成器：

```bat
cmake -S . -B build/vs2026 -G "Visual Studio 18 2026" -A x64
cmake --build build/vs2026 --config Debug
```

#### 一键构建脚本

也可以直接双击仓库根目录的 `Build.bat`，脚本会配置并构建 Debug。构建 Release：

```bat
Build.bat Release
```

脚本会优先使用 `PATH` 中的 `cmake`，找不到时自动使用 Visual Studio 2026 自带的 CMake；如果第三方 submodule 尚未初始化，会先执行 `git submodule update --init --recursive`。

### 运行

```bat
bin\Debug\Sandbox\Sandbox.exe
```

构建产物输出到 `bin/<Config>/<目标名>`，例如：

```text
bin/Debug/Sandbox/Sandbox.exe
bin/Debug/AqueCore/AqueCore.lib
bin\Release\Sandbox\Sandbox.exe
```

### 项目结构

```text
CMakeLists.txt                    顶层构建入口
CMakePresets.json                 Visual Studio 2026 预设
Build.bat                         一键配置并构建脚本
cmake/AqueEngineHelpers.cmake     输出目录等公共辅助函数
cmake/AqueEngineDependencies.cmake 第三方依赖 target 定义
AqueCore/                         引擎源码、头文件、平台层、渲染层和第三方依赖
Sandbox/                          示例客户端应用
assets/                           示例资源（图片、字体）
docs/                             开发路线图与设计文档
```

### 第三方依赖关系

| 依赖 | 来源 | CMake target | 说明 |
| --- | --- | --- | --- |
| GLFW | submodule | `glfw::glfw` | 直接使用上游自带的 CMake 工程 |
| spdlog | submodule | `spdlog::spdlog_header_only` | 保持原有的纯头文件使用方式 |
| Dear ImGui | submodule | `imgui::imgui` | 只编译核心源文件，后端随引擎一起编译 |
| glad | 仓库内文件 | `glad::glad` | 上游没有 CMake，仓库内定义静态库 |
| stb_image | 仓库内单头文件 | 无独立 target | `Texture2D` 用它解码 PNG/JPG |
| GLM | submodule | `glm::glm` | 头文件数学库，相机和变换使用 |
| FreeType | submodule | `freetype` | 字体加载与字形光栅化 |
| EnTT | 仓库内单头文件 | 无独立 target | 纯 ECS，实体与组件存储 |
| nlohmann/json | 仓库内单头文件 | 无独立 target | 场景序列化 |

依赖的传递关系由 CMake target 管理：

- `AqueCore` 以 `PUBLIC` 方式链接 GLFW、glad、ImGui、spdlog 和 `opengl32`，因此使用 `AqueCore` 的程序会自动获得这些库的头文件路径、编译宏和链接依赖。
- `Sandbox` 只需要链接 `AqueCore`。

### 说明

- 新增引擎源文件后，需要把对应 `.cpp` 加入 `AqueCore/CMakeLists.txt`。
- 修改 `CMakeLists.txt` 或第三方依赖后，重新执行一次配置即可。
- `build`、`bin`、`.vs`、Visual Studio 用户配置和 ImGui `.ini` 布局文件都是生成物，已被 Git 忽略。
- 示例字体是 Noto Sans SC 的 OFL 子集，许可证见 `assets/fonts/OFL.txt`；正式项目请替换为完整字体。

## English

AqueCore is a small C++20 game engine sandbox project for Windows. The repository contains the engine runtime in `AqueCore` and a sample client application in `Sandbox`.

See [docs/ENGINE_ROADMAP.md](docs/ENGINE_ROADMAP.md) for the engine's development roadmap.

### Requirements

- Windows
- Visual Studio 2026 with C++ desktop development tools
- CMake 3.24 or newer (the `vs2026` preset uses the Visual Studio 18 generator, so use the CMake 4.x bundled with Visual Studio 2026; make sure `cmake` is on `PATH` for command-line builds)
- Git with submodule support

If `cmake` is not available on the command line, use the copy shipped with Visual Studio at
`Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe`, or install CMake separately and add it to `PATH`.

### Setup

Clone the repository and initialize third-party dependencies:

```bat
git submodule update --init --recursive
```

The external dependencies are stored as Git submodules under `AqueCore/vendor`:

- GLFW (submodule)
- spdlog (submodule)
- Dear ImGui (submodule)
- glad (committed directly under `AqueCore/vendor/glad`)

If the dependency directories are empty, CMake configuration fails with an explicit message asking you to run the command above.

### Configure And Build

#### Visual Studio

Open the repository root with **File → Open → Folder**. Visual Studio picks up the `vs2026` preset from `CMakePresets.json`; select the `Debug` or `Release` configuration and build.

The startup project is already set to `Sandbox`.

#### Command Line

From a "Developer PowerShell for VS 2026":

```bat
cmake --preset vs2026
cmake --build --preset debug
```

Release:

```bat
cmake --build --preset release
```

Without presets:

```bat
cmake -S . -B build/vs2026 -G "Visual Studio 18 2026" -A x64
cmake --build build/vs2026 --config Debug
```

#### One-Click Build Script

You can also double-click `Build.bat` in the repository root; it configures and builds Debug. To build Release:

```bat
Build.bat Release
```

The script uses `cmake` from `PATH` when available, otherwise falls back to the CMake bundled with Visual Studio 2026. If the third-party submodules are missing, it runs `git submodule update --init --recursive` first.

### Run

```bat
bin\Debug\Sandbox\Sandbox.exe
```

Artifacts are written to `bin/<Config>/<target>`:

```text
bin/Debug/Sandbox/Sandbox.exe
bin/Debug/AqueCore/AqueCore.lib
bin\Release\Sandbox\Sandbox.exe
```

### Project Layout

```text
CMakeLists.txt                      Top-level build entry point
CMakePresets.json                   Visual Studio 2026 presets
Build.bat                           One-click configure and build script
cmake/AqueEngineHelpers.cmake       Shared helpers such as output directories
cmake/AqueEngineDependencies.cmake  Third-party target definitions
AqueCore/                           Engine source, headers, platform layer, renderer, vendor dependencies
Sandbox/                            Example client application
assets/                            Sample assets (images, fonts)
docs/                               Development roadmap and design documents
```

### Third-Party Dependencies

| Dependency | Source | CMake target | Notes |
| --- | --- | --- | --- |
| GLFW | submodule | `glfw::glfw` | Uses the upstream CMake project |
| spdlog | submodule | `spdlog::spdlog_header_only` | Kept header-only as before |
| Dear ImGui | submodule | `imgui::imgui` | Core sources only; backends build with the engine |
| glad | committed files | `glad::glad` | Static library defined in this repository |
| stb_image | committed single header | no separate target | Used by `Texture2D` to decode PNG/JPG |
| GLM | submodule | `glm::glm` | Header-only math library used by cameras and transforms |
| FreeType | submodule | `freetype` | Font loading and glyph rasterization |
| EnTT | committed single header | no separate target | Pure ECS entity and component storage |
| nlohmann/json | committed single header | no separate target | Scene serialization |

Dependency propagation is handled by CMake targets:

- `AqueCore` links GLFW, glad, ImGui, spdlog and `opengl32` as `PUBLIC` dependencies, so consumers automatically inherit include directories, compile definitions and link dependencies.
- `Sandbox` only links `AqueCore`.

### Notes

- After adding an engine source file, add its `.cpp` to `AqueCore/CMakeLists.txt`.
- Re-run configure after changing `CMakeLists.txt` or third-party dependencies.
- `build`, `bin`, `.vs`, Visual Studio user files and ImGui `.ini` layout files are generated and ignored by Git.
- The sample font is an OFL subset of Noto Sans SC; see `assets/fonts/OFL.txt`. Replace it with a full font for production.
