@echo off
setlocal
cd /d "%~dp0"
call BUILD.BAT
if errorlevel 1 goto failed
"TOOLS\dosbox-x.exe" -conf LAB.CONF -fastlaunch -nopromptfolder
if errorlevel 1 goto failed
exit /b 0
:failed
pause
exit /b 1
