@echo off
setlocal
cd /d "%~dp0.." || exit /b 1
call batch\chkenv.bat || exit /b 1
if not exist LIB mkdir LIB
set "OPTS=/nologo /TC /std:c17 /utf-8 /IInclude"
call batch\bldlib.bat || exit /b 1
cl %OPTS% /O2 C\STSC_gen.c C\STSC_mode.c C\STSC_UI.c ^
    LIB\STSC.lib /FoLIB\ /FeSTSC_gen.exe
exit /b %errorlevel%
