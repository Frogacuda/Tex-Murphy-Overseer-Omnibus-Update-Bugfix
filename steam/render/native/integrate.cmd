@echo off
setlocal
cd /d "%~dp0"
if not exist native\build mkdir native\build
set "r=..\..\steam\render"
set "cc=cl /nologo /std:c++17 /MT /O2 /EHsc /arch:SSE2 /I%r% /Iittiam\common /Iittiam\decoder /Fo:native\build\"
set "libs=sse\select_sse.obj native\build\recovered.obj sse.lib dec.lib winmm.lib ole32.lib uuid.lib d3d11.lib dxgi.lib user32.lib"
call compile.cmd || exit /b 1
call kernels.cmd || exit /b 1
copy /y "%r%\build\game.text" native\build\ >nul || exit /b 1

ml /nologo /c /Fonative\build\reserve.obj %r%\reserve.asm || exit /b 1
cl /nologo /O2 /MT /arch:SSE2 /std:c11 /FIport.h /FIstdio.h /I. /Iittiam\common /Iittiam\decoder /Iittiam\common\x86 /Iittiam\decoder\x86 /c recovered.c /Fo:native\build\recovered.obj || exit /b 1
%cc% /c play.cpp %r%\gpu.cpp %r%\game.cpp %r%\host.cpp %r%\..\audio\adapter.cpp %r%\..\audio\output.cpp %r%\..\audio\mixer.cpp %r%\..\midi\music.cpp || exit /b 1
set "b=native\build"
link /nologo %b%\reserve.obj %b%\host.obj %b%\game.obj %b%\play.obj %b%\gpu.obj %b%\adapter.obj %b%\output.obj %b%\mixer.obj %b%\music.obj /out:%b%\host.exe /map:%b%\host.map /safeseh:no /manifest:no /subsystem:windows /opt:noref,noicf /base:0x400000 %libs% || exit /b 1
%cc% %r%\adapter_test.cpp %b%\music.obj %b%\gpu.obj %b%\play.obj %libs% /Fe:%b%\AdapterTest.exe || exit /b 1
%cc% %r%\test.cpp %b%\gpu.obj /Fe:%b%\RenderTest.exe d3d11.lib dxgi.lib user32.lib || exit /b 1
%cc% NativeTest.cpp %libs% /Fe:%b%\NativeTest.exe || exit /b 1
%cc% ThreadTest.cpp %libs% /Fe:%b%\ThreadTest.exe || exit /b 1
if "%OVERSEER_LONG_MOVIE_TEST%"=="1" (
    %cc% IdleTest.cpp %b%\music.obj %b%\gpu.obj %b%\play.obj %libs% /Fe:%b%\IdleTest.exe || exit /b 1
    %b%\IdleTest.exe "%~1\DATA\C26\C26.002" || exit /b 1
)
cd native
node ..\..\..\steam\render\link.cjs "%~1\OVERSEER.EXE" || exit /b 1
node ..\..\..\steam\render\audit-runtime.cjs || exit /b 1
dumpbin /dependents build\Overseer.Current.exe
