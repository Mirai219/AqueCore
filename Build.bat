@echo off
setlocal EnableExtensions

pushd "%~dp0"

rem ---------------------------------------------------------------------------
rem Configuration (Debug by default, Release via argument)
rem ---------------------------------------------------------------------------
set "CONFIG=%~1"
if not defined CONFIG set "CONFIG=Debug"

if /I "%CONFIG%"=="Debug" (
    set "PRESET=debug"
) else if /I "%CONFIG%"=="Release" (
    set "PRESET=release"
) else (
    echo Usage: %~nx0 [Debug^|Release]
    echo Example: %~nx0 Release
    goto :usage
)

rem ---------------------------------------------------------------------------
rem Initialize submodules when the vendor sources are missing
rem ---------------------------------------------------------------------------
if not exist "AqueCore\vendor\glfw\include\GLFW\glfw3.h" (
    echo [INFO] Third-party submodules are not initialized.
    echo        Running: git submodule update --init --recursive
    git submodule update --init --recursive
    if errorlevel 1 goto :fail
)

rem ---------------------------------------------------------------------------
rem Locate CMake: PATH first, then the copy bundled with Visual Studio
rem ---------------------------------------------------------------------------
set "CMAKE_EXE="
where cmake >nul 2>nul
if not errorlevel 1 set "CMAKE_EXE=cmake"

if defined CMAKE_EXE goto :cmake_ready

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto :cmake_fallback

for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -property installationPath`) do set "VSPATH=%%i"
if not defined VSPATH goto :cmake_fallback
set "CMAKE_EXE=%VSPATH%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
if exist "%CMAKE_EXE%" goto :cmake_ready

:cmake_fallback
set "CMAKE_EXE="
if exist "%ProgramFiles%\CMake\bin\cmake.exe" set "CMAKE_EXE=%ProgramFiles%\CMake\bin\cmake.exe"
if exist "%ProgramFiles(x86)%\CMake\bin\cmake.exe" set "CMAKE_EXE=%ProgramFiles(x86)%\CMake\bin\cmake.exe"
if defined CMAKE_EXE goto :cmake_ready

echo [ERROR] CMake was not found.
echo Install CMake, or open this folder directly in Visual Studio 2026.
goto :fail

:cmake_ready
echo Using CMake: %CMAKE_EXE%
echo.

rem ---------------------------------------------------------------------------
rem Configure and build
rem ---------------------------------------------------------------------------
echo [1/2] Configuring project (Visual Studio 2026, x64)...
"%CMAKE_EXE%" --preset vs2026
if errorlevel 1 goto :fail

echo.
echo [2/2] Building %CONFIG%...
"%CMAKE_EXE%" --build --preset %PRESET%
if errorlevel 1 goto :fail

echo.
echo Build succeeded.
echo   Executable: bin\%CONFIG%\Sandbox\Sandbox.exe
echo   Solution:   build\vs2026\AqueEngine.slnx
goto :done

:fail
echo.
echo [ERROR] Build failed.
popd
if /I not "%AQUE_NO_PAUSE%"=="1" pause
exit /b 1

:usage
popd
if /I not "%AQUE_NO_PAUSE%"=="1" pause
exit /b 1

:done
popd
if /I not "%AQUE_NO_PAUSE%"=="1" pause
exit /b 0
