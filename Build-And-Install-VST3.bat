@echo off
setlocal
echo Building and installing 444.1 hz VST3 for Windows...
powershell -ExecutionPolicy Bypass -File "%~dp0Build-And-Install-VST3.ps1"
if errorlevel 1 (
  echo.
  echo Build failed. Install Visual Studio 2022 with Desktop development with C++.
  pause
  exit /b 1
)
echo.
echo 444.1 hz was installed to the Windows VST3 folder.
pause
