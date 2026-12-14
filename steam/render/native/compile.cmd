@echo off
set "inc=/I. /Iittiam\common /Iittiam\decoder /Iittiam\common\x86 /Iittiam\decoder\x86"
cl /nologo /O2 /MT /arch:SSE2 /std:c11 /FIport.h %inc% /c /Fo:obj\ @files.rsp select_video.c select_fields.c >compile.txt 2>&1
if errorlevel 1 (findstr /i "error" compile.txt & exit /b 1)
cl /nologo /O2 /MT /c /Fo:obj\ threads.c
if errorlevel 1 exit /b 1
lib /nologo /out:dec.lib obj\*.obj
