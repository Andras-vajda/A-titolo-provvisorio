@echo off
setlocal
cd /d "%~dp0.." || exit /b 1
call batch\chkenv.bat || exit /b 1
if not exist LIB mkdir LIB
set "OPTS=/nologo /TC /std:c17 /utf-8 /IInclude"
cl %OPTS% /Zi /Od /MDd /DLIB_TEST C\STSC.c /FoLIB\ /FeSTSC_test.exe || exit /b 1
STSC_test.exe
exit /b %errorlevel%
