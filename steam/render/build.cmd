@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
for %%s in (world overlay) do (
fxc /nologo /O3 /T vs_4_0 /E %%s /Vn %%s /Fh build/%%s.h render.hlsl
if errorlevel 1 exit /b 1
)
for %%s in (surface layer film filmRange linearRange displayGamma) do (
fxc /nologo /O3 /T ps_4_0 /E %%s /Vn %%s /Fh build/%%s.h render.hlsl
if errorlevel 1 exit /b 1
)
set "CC=cl /nologo /std:c++17 /MT /O2 /EHsc /W4 /Fo:build\"
%CC% gpu.cpp test.cpp /Fe:build/RenderTest.exe d3d11.lib dxgi.lib user32.lib
if errorlevel 1 exit /b 1
if not defined FF set "FF=build\ffmpeg-7.1.6"
copy /Y "%FF%\COPYING.LGPLv2.1" build\OVPlay-LGPL.txt >nul
if errorlevel 1 exit /b 1
copy /Y FFmpeg.txt build\OVPlay-FFmpeg.txt >nul
if errorlevel 1 exit /b 1
set "DVDLIBS=%FF%\libavcodec\avcodec.lib %FF%\libavformat\avformat.lib %FF%\libavutil\avutil.lib %FF%\libswresample\swresample.lib winmm.lib ole32.lib uuid.lib"
%CC% /external:I%FF% /external:W0 movie_test.cpp /Fe:build/MovieTest.exe %DVDLIBS%
if errorlevel 1 exit /b 1
ml /nologo /c /Fobuild\reserve.obj reserve.asm
if errorlevel 1 exit /b 1
%CC% /external:I%FF% /external:W0 /c game.cpp movie.cpp host.cpp ..\audio\adapter.cpp ..\audio\output.cpp ..\audio\mixer.cpp ..\midi\music.cpp
if errorlevel 1 exit /b 1
link /nologo build\reserve.obj build\host.obj build\game.obj build\movie.obj build\gpu.obj build\adapter.obj build\output.obj build\mixer.obj build\music.obj /out:build\host.exe /map:build\host.map /safeseh:no /manifest:no /subsystem:windows /opt:noref,noicf /base:0x400000 %DVDLIBS% d3d11.lib dxgi.lib user32.lib
if errorlevel 1 exit /b 1
%CC% adapter_test.cpp build/gpu.obj build/movie.obj %DVDLIBS% /Fe:build/AdapterTest.exe d3d11.lib dxgi.lib user32.lib
if errorlevel 1 exit /b 1
