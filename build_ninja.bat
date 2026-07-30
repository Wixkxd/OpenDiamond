@echo off
chcp 65001

if not exist build_ninja (
    mkdir build_ninja
)

cd build_ninja

cmake -G "Ninja" -DCMAKE_MAKE_PROGRAM="C:/devkitPro/msys2/usr/bin/ninja.exe" -DCMAKE_TOOLCHAIN_FILE="C:/devkitPro/cmake/WiiU.cmake" ..
if %errorlevel% neq 0 (
    echo.
    echo CMake failed.
    cd ..
    pause
    exit /b %errorlevel%
)

ninja -j2 OpenDiamondWUPS
if %errorlevel% neq 0 (
    echo.
    echo Ninja build failed.
    cd ..
    pause
    exit /b %errorlevel%
)


cd ..
echo.
echo OpenDiamond WUPS plugin build finished successfully.
pause
