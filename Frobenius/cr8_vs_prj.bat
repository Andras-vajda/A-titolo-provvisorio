@echo off
setlocal
cd /d "%~dp0" || exit /b 1
cmake -S . -B build\vs -G "Visual Studio 17 2022" -A x64 || exit /b 1
cmake --build build\vs --config Release || exit /b 1
ctest --test-dir build\vs -C Release --output-on-failure
exit /b %errorlevel%
