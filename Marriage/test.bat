@echo off
if "%1"=="" (
  echo USO: test ^<size^>
  exit /b 1
)
:loop
RndData %1 > GI_data_rnd.h
cl /nologo /W4 /O2 /DRET_COUNT /DDATAFILE=\"GI_data_rnd.h\" Stable_GI.c
Stable_GI > stable_%1.txt
set /a val=8 * %1
if %ERRORLEVEL% LSS %val% goto loop
