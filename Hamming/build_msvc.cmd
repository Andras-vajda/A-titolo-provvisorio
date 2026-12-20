@echo off
setlocal
pushd "%~dp0" || exit /b 1
for %%F in (Knuth Hamming_DL ksubset_DL) do (
    cl /nologo /TC /std:c11 /O2 /W4 C\%%F.c /Fe:%%F.exe || goto fail
)
python verify.py || goto fail
popd
exit /b 0
:fail
popd
exit /b 1
