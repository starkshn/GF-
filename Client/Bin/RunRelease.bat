@echo off
setlocal
pushd "%~dp0"
"x64\Release\Client.exe"
set "result=%errorlevel%"
popd
exit /b %result%
