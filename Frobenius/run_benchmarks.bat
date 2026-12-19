@echo off
setlocal
cd /d "%~dp0" || exit /b 1
bin\bench_frobenius.exe || exit /b 1
py -3 Frobenius_solver.py --benchmark || exit /b 1
if /i not "%~1"=="all" exit /b 0
cargo run --release -- --benchmark || exit /b 1
bin\frobenius_hs.exe
exit /b %errorlevel%
