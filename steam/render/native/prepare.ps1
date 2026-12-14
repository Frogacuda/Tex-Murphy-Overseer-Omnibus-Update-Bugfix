$ErrorActionPreference='Stop'
New-Item -ItemType Directory -Force obj |Out-Null
$s=Get-Content ittiam/CMakeLists.txt -Raw
$files=[regex]::Matches($s,'\$\{MPEG2_ROOT\}/((?:common|decoder)/\w+\.c)"') | ForEach-Object { $_.Groups[1].Value } |Where-Object {$_ -ne 'common/ithread.c'}
$files | ForEach-Object {"ittiam/$_"} | Set-Content files.rsp -Encoding ascii
$d=Get-Content ittiam/decoder/x86/impeg2d_function_selector.c -Raw
$d.Substring(0,$d.IndexOf('    switch('))+"}\nvoid impeg2d_init_arch(void *p){((dec_state_t*)p)->e_processor_arch=ARCH_X86_GENERIC;}".Replace('\n',[Environment]::NewLine) | Set-Content select_video.c
$d=Get-Content ittiam/common/x86/ideint_function_selector.c -Raw
$d.Substring(0,$d.IndexOf('    switch('))+'} ICV_ARCH_T ideint_default_arch(void){return ICV_X86_GENERIC;}' |Set-Content select_fields.c
(Get-Content select_video.c -Raw).Replace('impeg2d_init_function_ptr_generic(pv_codec);','impeg2d_init_function_ptr_generic(pv_codec); impeg2d_init_function_ptr_sse42(pv_codec);') | Set-Content select_sse.c
