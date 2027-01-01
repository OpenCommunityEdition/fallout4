// The inline functions and templates of headers that the original's compiler wrote out for BSDirectAtModifierUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
float (*phkMath_clamp_float_int_float)(float, int, float) = &hkMath::clamp<float, int, float>;
float (*phkMath_clamp_float_float_int)(float, float, int) = &hkMath::clamp<float, float, int>;
