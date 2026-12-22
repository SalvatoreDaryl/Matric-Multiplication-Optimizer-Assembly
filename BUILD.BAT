@echo off
setlocal
cd /d "%~dp0"
set "ASM=TOOLS\NASM.EXE"
if not exist "%ASM%" set "ASM=nasm"
"%ASM%" -f bin -Werror MATOPT.ASM -o MATOPT.COM
if errorlevel 1 (
  echo Assembly failed. Check the source and NASM installation.
  exit /b 1
)
echo Built MATOPT.COM
