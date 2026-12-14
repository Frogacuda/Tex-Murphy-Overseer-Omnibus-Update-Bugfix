@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
for %%s in (world overlay) do (
fxc /nologo /O3 /T vs_4_0 /E %%s /Vn %%s /Fh build/%%s.h render.hlsl
if errorlevel 1 exit /b 1
)
for %%s in (surface opaqueSurface layer film filmRange linearRange displayGamma) do (
fxc /nologo /O3 /T ps_4_0 /E %%s /Vn %%s /Fh build/%%s.h render.hlsl
if errorlevel 1 exit /b 1
)
exit /b 0
