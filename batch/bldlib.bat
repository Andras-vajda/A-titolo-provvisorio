@echo off
setlocal
cd /d "%~dp0.." || exit /b 1
call batch\chkenv.bat || exit /b 1
if not exist LIB mkdir LIB
set "OPTS=/nologo /TC /std:c17 /utf-8 /IInclude"
cl %OPTS% /O2 /c C\STSC.c /FoLIB\STSC.obj || exit /b 1
lib /nologo /out:LIB\STSC.lib LIB\STSC.obj
exit /b %errorlevel%
