@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
pushd build
set "CC=cl /nologo /std:c++17 /MT /O2 /W4 /EHsc /permissive- /D_WIN32_WINNT=0x0601"
%CC% ..\test.cpp ..\adapter.cpp ..\output.cpp ..\mixer.cpp /Fe:AudioTests.exe /link winmm.lib ole32.lib uuid.lib
if errorlevel 1 exit /b 1
AudioTests.exe
if errorlevel 1 exit /b 1
popd
