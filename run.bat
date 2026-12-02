@echo off
cd /d "%~dp0"
where gcc >nul 2>nul
if errorlevel 1 (
  echo GCC was not found. Install MinGW-w64 and add its bin folder to PATH.
  pause
  exit /b 1
)
if not exist data mkdir data
gcc main.c -o bloodconnect.exe -lws2_32 -Wall
if errorlevel 1 (
  echo Build failed. Check the compiler messages above.
  pause
  exit /b 1
)
bloodconnect.exe
pause
