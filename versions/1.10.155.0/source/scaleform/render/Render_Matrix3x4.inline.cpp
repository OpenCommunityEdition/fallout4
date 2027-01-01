// The inline functions and templates of headers that the original's compiler wrote out for Render_Matrix3x4.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "scaleform/kernel/sf_simd_sse.h"

template __m128 Scaleform::SIMD::SSE::InstructionSet::Splat<1>(__m128);
template __m128 Scaleform::SIMD::SSE::InstructionSet::Splat<2>(__m128);
template __m128 Scaleform::SIMD::SSE::InstructionSet::Splat<0>(__m128);
