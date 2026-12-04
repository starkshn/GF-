@echo off
setlocal
pushd "%~dp0"
"x64\Debug\Tool.exe"
set "result=%errorlevel%"
popd
exit /b %result%
