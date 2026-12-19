@echo off
setlocal
cd /d "%~dp0" || exit /b 1
set "CC=bcc64x"
if /i "%~1"=="bcc32x" set "CC=bcc32x"
if /i "%~1"=="clang" set "CC=clang"
if /i "%~1"=="clang-cl" (
    set "CC=clang-cl"
    goto ready
)
if not "%~1"=="" if /i not "%~1"=="%CC%" exit /b 2
:ready
where %CC% >nul || exit /b 1
if not exist bin mkdir bin
for %%F in (Frobenius test_frobenius bench_frobenius confronto) do (
    if /i "%CC%"=="clang-cl" (
        clang-cl /TC /std:c17 /W4 /O2 /Fobin\%%F.obj /Febin\%%F.exe %%F.c || exit /b 1
    ) else (
        %CC% -std=c99 -O2 -Wall -o bin\%%F.exe %%F.c || exit /b 1
    )
)
bin\test_frobenius.exe
exit /b %errorlevel%
