#pragma once
#include <emmintrin.h>
#include <xmmintrin.h>

namespace Scaleform {

namespace SIMD {

namespace SSE {

class InstructionSet {
public:
    static bool HasSSE2Support() { return true; }
    static bool SupportsIntegerIntrinsics();
    static __m128i LoadAligned(const __m128i *);
    static __m128 LoadAligned(const float *);
    static void StoreAligned(float *, __m128);
    static void StreamAligned(__m128i *, __m128i);
    static __m128i Set1(unsigned short);
    static __m128 UnpackLo(__m128, __m128);
    static __m128 UnpackHi(__m128, __m128);
    static __m128 Multiply(__m128, __m128);
    static __m128 Divide(__m128, __m128);
    static __m128 Dot3(__m128, __m128);
    static __m128 Add(__m128, __m128);
    static __m128i Add16(__m128i, __m128i);
    static __m128 MultiplyAdd(__m128, __m128, __m128);
    static __m128 Min(__m128, __m128);
    static __m128 Max(__m128, __m128);
    static __m128 And(__m128, __m128);
    static __m128 Or(__m128, __m128);
    static __m128 CompareGE(__m128, __m128);
    static bool CompareEQ_Any(__m128, __m128);
    static bool CompareEQ_All(__m128, __m128);
    static __m128 ReciprocalSqrt(__m128);
    static __m128 Reciprocal(__m128);
    static __m128 Subtract(__m128, __m128);
    static __m128 Abs(__m128);
    static __m128 Select(__m128, __m128, __m128);
    static void Prefetch(const void *, int);
};

}  // namespace SSE

}  // namespace SIMD

}  // namespace Scaleform
