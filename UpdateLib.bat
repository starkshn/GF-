@echo off
setlocal
set "configuration=%~1"
if not defined configuration set "configuration=Debug"
if /I not "%configuration%"=="Debug" if /I not "%configuration%"=="Release" exit /b 2
pushd "%~dp0"
set "engineOutput=Engine\Bin\x64\%configuration%"
if not exist "%engineOutput%\Engine.dll" (
  echo Build Engine x64 %configuration% first.
  popd
  exit /b 1
)
xcopy /y /s "Engine\Public\*.*" "EngineSDK\Inc\" >nul
xcopy /y /s "Engine\Bin\ShaderFiles\*.*" "EngineSDK\hlsl\" >nul
if not exist "EngineSDK\Lib\x64\%configuration%" mkdir "EngineSDK\Lib\x64\%configuration%"
copy /y "%engineOutput%\Engine.lib" "EngineSDK\Lib\x64\%configuration%\Engine.lib" >nul
for %%P in (Client Tool Map_Tool Class) do (
  if not exist "%%P\Bin\x64\%configuration%" mkdir "%%P\Bin\x64\%configuration%"
  copy /y "%engineOutput%\Engine.dll" "%%P\Bin\x64\%configuration%\Engine.dll" >nul
  for %%D in (assimp-vc143-mt.dll assimp-vc143-mtd.dll fmodL.dll) do copy /y "Engine\Bin\%%D" "%%P\Bin\x64\%configuration%\%%D" >nul
)
popd
