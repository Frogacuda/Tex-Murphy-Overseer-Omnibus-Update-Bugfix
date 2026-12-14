$s=Get-Content ittiam/fuzzer/mpeg2_dec_fuzzer.cpp -Raw
$s=$s.Substring(0,$s.IndexOf('void Codec::decodeHeader')).Replace('private:', 'public:').Replace('3840','720').Replace('2160','480').Replace('mDeinterlace = 1','mDeinterlace = 0').Replace('mKeepThreadsActive = 1','mKeepThreadsActive = 0').Replace('free(ps_mem_rec->pv_base)','_aligned_free(ps_mem_rec->pv_base)').Replace('free(mOutBufHandle.pu1_bufs[i])','_aligned_free(mOutBufHandle.pu1_bufs[i])')
$s=$s.Replace('#include <stddef.h>',(@("#include <malloc.h>","static int posix_memalign(void**p,size_t a,size_t n){*p=_aligned_malloc(n,a);return !*p;}","#include <stddef.h>") -join [environment]::NewLine))
$s |Set-Content api.inc
