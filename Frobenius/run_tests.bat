@echo off
setlocal
cd /d "%~dp0" || exit /b 1
bin\test_frobenius.exe || exit /b 1
py -3 Frobenius_solver.py --test || exit /b 1
py -3 verifica.py --c bin\confronto.exe || exit /b 1
if /i not "%~1"=="all" exit /b 0
cargo run --release -- --test || exit /b 1
ghc -O2 -outputdir bin -main-is Frobenius.main Frobenius.hs -o bin\frobenius_hs.exe || exit /b 1
bin\frobenius_hs.exe
exit /b %errorlevel%
