@echo off
if not exist sse mkdir sse
set "inc=/I. /Iittiam\common /Iittiam\decoder /Iittiam\common\x86 /Iittiam\decoder\x86"
cl /nologo /O2 /MT /arch:SSE2 /std:c11 /FIsse2.h %inc% /c /Fo:sse\ ittiam\common\x86\impeg2_*_sse42_intr.c ittiam\decoder\x86\impeg2d_function_selector_sse42.c select_sse.c
if errorlevel 1 exit /b 1
lib /nologo /out:sse.lib sse\*.obj
if errorlevel 1 exit /b 1
