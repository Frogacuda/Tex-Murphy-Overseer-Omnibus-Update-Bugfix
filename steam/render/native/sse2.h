// SSE2 equivalents for the four newer intrinsics used in the upstream kernels.
#include "port.h"
#include <immintrin.h>
static __forceinline __m128i widen_s16(__m128i x){
 return _mm_unpacklo_epi16(x,_mm_srai_epi16(x,15));
}
static __forceinline __m128i bias32(__m128i x){
 return _mm_sub_epi32(_mm_andnot_si128(_mm_srai_epi32(x,31),x),_mm_set1_epi32(32768));
}
static __forceinline __m128i narrow_u16(__m128i x,__m128i y){
 return _mm_xor_si128(_mm_packs_epi32(bias32(x),bias32(y)),_mm_set1_epi16(-32768));
}
#define _mm_cvtepi16_epi32 widen_s16
#define _mm_cvtepu16_epi32(x) _mm_unpacklo_epi16((x),_mm_setzero_si128())
#define _mm_cvtepu8_epi16(x) _mm_unpacklo_epi8((x),_mm_setzero_si128())
#define _mm_packus_epi32 narrow_u16
