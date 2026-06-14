# AqueCore

AqueCore is a small C++20 game engine sandbox project for Windows. The repository contains the engine runtime in `AqueCore` and a sample client application in `Sandbox`.

## Requirements

- Windows
- Visual Studio 2026 with C++ desktop development tools
- Git with submodule support

## Setup

Clone the repository and initialize third-party dependencies:

```bat
git submodule update --init --recursive
```

The external dependencies are stored as Git submodules under `AqueCore/vendor`:

- GLFW
- glad
- Dear ImGui
- spdlog

## Generate Projects

Run the project generator from the repository root:

```bat
GenerateProject.bat
```

This uses the bundled Premake executable at `vendor/bin/premake/premake5.exe` and generates Visual Studio project files for the engine, sandbox, and vendor libraries.

Generated project files for vendor libraries are written under `build/generated` so submodule directories stay clean.

## Build And Run

Open `AqueEngine.slnx` in Visual Studio, select `Debug|x64`, and build the `Sandbox` project.

The build output is written to:

```text
bin/Debug-windows-x86_64/Sandbox
```

## Project Layout

```text
AqueCore/              Engine source, headers, platform layer, renderer, vendor dependencies
Sandbox/               Example client application
vendor/bin/premake/    Bundled Premake executable
premake5.lua           Build generation script
GenerateProject.bat    Visual Studio project generation helper
```

## Notes

- Run `GenerateProject.bat` again after changing `premake5.lua`.
- `bin`, `bin-int`, `build`, Visual Studio files, and ImGui `.ini` layout files are generated and ignored by Git.
