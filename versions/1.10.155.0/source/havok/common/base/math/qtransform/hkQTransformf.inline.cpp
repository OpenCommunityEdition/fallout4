// The inline functions and templates of headers that the original's compiler wrote out for hkQTransformf.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkQTransformf;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qtransform/hkqtransformf.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
