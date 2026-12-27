@echo off
setlocal EnableExtensions
cd /d "%~dp0"
set "ERRLOG=%CD%\build-error-latest.log"

>"%ERRLOG%" echo [%DATE% %TIME%] TETHER 1.1.0 build launcher started
>>"%ERRLOG%" echo Project: %CD%

set "PS=%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe"
if not exist "%PS%" set "PS=powershell.exe"
set "BOOTSTRAP=%CD%\build-hooks\launch-standard.ps1"

if not exist "%BOOTSTRAP%" (
  >>"%ERRLOG%" echo ERROR: Local PowerShell bootstrap is missing: %BOOTSTRAP%
  echo ERROR: Local PowerShell bootstrap is missing:
  echo   %BOOTSTRAP%
  echo Upload this file: "%ERRLOG%"
  exit /b 2
)

if not exist "%PS%" (
  where powershell.exe >nul 2>&1
  if errorlevel 1 (
    >>"%ERRLOG%" echo ERROR: Windows PowerShell was not found.
    echo ERROR: Windows PowerShell was not found.
    echo Upload this file: "%ERRLOG%"
    exit /b 9009
  )
)

>>"%ERRLOG%" echo PowerShell: %PS%
>>"%ERRLOG%" echo [%DATE% %TIME%] Starting local PowerShell bootstrap

rem IMPORTANT: No project path is passed on the native command line.  %~dp0 ends
rem in a backslash and historically caused quoting/argument parsing failures when
rem handed directly to powershell.exe.  The bootstrap resolves the project path
rem from $PSScriptRoot inside PowerShell instead.
"%PS%" -NoLogo -NoProfile -ExecutionPolicy Bypass -File "%BOOTSTRAP%"
set "RC=%ERRORLEVEL%"

if not "%RC%"=="0" (
  if not exist "%ERRLOG%" >"%ERRLOG%" echo [%DATE% %TIME%] TETHER build failed before a detailed log was created.
  >>"%ERRLOG%" echo [%DATE% %TIME%] TETHER launcher exit code: %RC%
  echo.
  echo BUILD FAILED - exit code %RC%
  echo Upload this file: "%ERRLOG%"
  exit /b %RC%
)

if exist "%ERRLOG%" del /q "%ERRLOG%" >nul 2>&1
echo.
echo BUILD SUCCESS
exit /b 0
