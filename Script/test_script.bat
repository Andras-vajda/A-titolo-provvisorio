@echo off
setlocal
cd /d "%~dp0" || exit /b 1
python Gen_LUT.py || exit /b 1
move /y STSC_LUT.h python_lut.h >nul || exit /b 1
tclsh Gen_LUT.tcl || exit /b 1
move /y STSC_LUT.h tcl_lut.h >nul || exit /b 1
lua gen_lut.lua || exit /b 1
move /y STSC_LUT.h lua_lut.h >nul || exit /b 1
pushd data || exit /b 1
setlocal enabledelayedexpansion
set "files="
for %%F in (TD_*.csv) do set "files=!files! %%F"
mawk -f ..\gen_lut.awk !files! > ..\STSC_LUT.h
set "rc=%errorlevel%"
popd
exit /b %rc%
