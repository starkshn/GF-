@echo off
setlocal
pushd "%~dp0"
"x64\Release\Tool.exe"
set "result=%errorlevel%"
popd
exit /b %result%
