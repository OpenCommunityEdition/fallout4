#pragma once
#include <emmintrin.h>
#include <xmmintrin.h>

namespace Scaleform {
namespace SIMD {
namespace SSE {

// The SSE2 version of the vector operations. Each has the same name on the other processors.
class InstructionSet {
public:
    static bool HasSSE2Support() { return true; }

    static bool SupportsIntegerIntrinsics() {
        static bool HasSSE2 = HasSSE2Support();
        return HasSSE2;
    }

    static __m128 LoadAligned(const float *p) { return _mm_load_ps(p); }
    static __m128i LoadAligned(const __m128i *p) { return _mm_loadu_si128(p); }
    static void StoreAligned(float *pdest, __m128 v) { _mm_store_ps(pdest, v); }
    static void StreamAligned(__m128i *pdest, __m128i v) { _mm_stream_si128(pdest, v); }

    // A vector with the given bits.
    template <unsigned V1, unsigned V2, unsigned V3, unsigned V4>
    static __m128 Constant() {
        static __m128i v = {
            (char)V1, (char)(V1 >> 8), (char)(V1 >> 16), (char)(V1 >> 24), (char)V2, (char)(V2 >> 8), (char)(V2 >> 16), (char)(V2 >> 24),
            (char)V3, (char)(V3 >> 8), (char)(V3 >> 16), (char)(V3 >> 24), (char)V4, (char)(V4 >> 8), (char)(V4 >> 16), (char)(V4 >> 24),
        };
        return *(const __m128 *)&v;
    }

    static __m128i Set1(unsigned short s) { return _mm_set1_epi16(s); }

    template <int V>
    static __m128 Splat(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(V, V, V, V)); }

    // Two elements of each vector.
    template <int A0, int A1, int B0, int B1>
    static __m128 Shuffle(__m128 a, __m128 b) { return _mm_shuffle_ps(a, b, _MM_SHUFFLE(B1, B0, A1, A0)); }

    static __m128 UnpackLo(__m128 a, __m128 b) { return _mm_unpacklo_ps(a, b); }
    static __m128 UnpackHi(__m128 a, __m128 b) { return _mm_unpackhi_ps(a, b); }

    static __m128 Multiply(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
    static __m128 Divide(__m128 a, __m128 b) { return _mm_div_ps(a, b); }
    static __m128 Dot3(__m128 a, __m128 b) {
        __m128 m = Multiply(a, b);
        return Add(Add(Splat<1>(m), Splat<0>(m)), Splat<2>(m));
    }
    static __m128 Add(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
    static __m128i Add16(__m128i a, __m128i b) { return _mm_add_epi16(a, b); }
    static __m128 MultiplyAdd(__m128 a, __m128 b, __m128 c) { return _mm_add_ps(_mm_mul_ps(a, b), c); }
    static __m128 Min(__m128 a, __m128 b) { return _mm_min_ps(a, b); }
    static __m128 Max(__m128 a, __m128 b) { return _mm_max_ps(a, b); }
    static __m128 And(__m128 a, __m128 b) { return _mm_and_ps(a, b); }
    static __m128 Or(__m128 a, __m128 b) { return _mm_or_ps(a, b); }

    static __m128 CompareGE(__m128 a, __m128 b) { return _mm_cmpge_ps(a, b); }
    static bool CompareEQ_Any(__m128 a, __m128 b) {
        int mask = _mm_movemask_ps(_mm_cmpneq_ps(a, b)) & 0xF;
        return (unsigned char)mask != 0xF;
    }
    static bool CompareEQ_All(__m128 a, __m128 b) {
        int mask = _mm_movemask_ps(_mm_cmpeq_ps(a, b)) & 0xF;
        return (unsigned char)mask == 0xF;
    }

    static __m128 ReciprocalSqrt(__m128 v) { return _mm_rsqrt_ps(v); }
    static __m128 Reciprocal(__m128 v) { return _mm_rcp_ps(v); }
    static __m128 Subtract(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
    static __m128 Abs(__m128 v) { return And(v, Constant<0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF>()); }

    // The bits of b where control is set, and those of a elsewhere.
    static __m128 Select(__m128 a, __m128 b, __m128 control) { return _mm_xor_ps(a, _mm_and_ps(control, _mm_xor_ps(a, b))); }

    static void Prefetch(const void *p, int offset) { _mm_prefetch((const char *)p + offset, _MM_HINT_T1); }

    template <class T>
    static void PrefetchObj(const T *p) { Prefetch(p, 0); }
};

}  // namespace SSE
}  // namespace SIMD
}  // namespace Scaleform
