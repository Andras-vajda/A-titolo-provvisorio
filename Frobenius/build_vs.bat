@echo off
setlocal
cd /d "%~dp0" || exit /b 1
where cl >nul || exit /b 1
if not exist bin mkdir bin
for %%F in (Frobenius test_frobenius bench_frobenius confronto) do (
    cl /nologo /TC /std:c17 /utf-8 /W4 /O2 /Fobin\%%F.obj /Febin\%%F.exe %%F.c || exit /b 1
)
bin\test_frobenius.exe
exit /b %errorlevel%
