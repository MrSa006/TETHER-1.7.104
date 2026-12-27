@echo off
setlocal EnableExtensions
cd /d "%~dp0"
if not defined SKSE_TOOLCHAIN_ROOT set "SKSE_TOOLCHAIN_ROOT=%~dp0..\_toolchain"
if not exist "%SKSE_TOOLCHAIN_ROOT%\CommonLibSSE-NG-v9.1.0\xmake.lua" (
  echo Missing CommonLibSSE-NG-v9.1.0. See BUILD-PORT.md for the pinned dependency.
  exit /b 2
)
where xmake >nul 2>&1
if errorlevel 1 (
  echo xmake is not installed or not on PATH.
  exit /b 3
)
xmake f -c -y -p windows -a x64 -m releasedbg --skyrim_se=n --skyrim_ae=y --skyrim_vr=n
if errorlevel 1 exit /b %ERRORLEVEL%
xmake build -y
exit /b %ERRORLEVEL%
