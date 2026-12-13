@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
set "CC=cl /nologo /EHsc /std:c++17 /W4 /MT /O2 /Fo:build\"
%CC% test.cpp music.cpp /Fe:build/test.exe winmm.lib
if errorlevel 1 exit /b 1
