@echo off
setlocal
pushd "%~dp0"
"x64\Release\MapTool.exe"
set "result=%errorlevel%"
popd
exit /b %result%
