@echo off
REM build.bat - Windows 构建脚本

set PROJECT_NAME=SIB9ToPTPConverter
set BUILD_DIR=build

echo Building %PROJECT_NAME%...

REM 创建构建目录
if not exist %BUILD_DIR% mkdir %BUILD_DIR%
cd %BUILD_DIR%

REM 配置项目（使用Visual Studio生成器）
cmake .. -G "Visual Studio 17 2022" -A x64

REM 编译项目
cmake --build . --config Release

echo Build completed successfully!
echo Executable located at: %BUILD_DIR%\Release\SIB9ToPTPConverter.exe
pause