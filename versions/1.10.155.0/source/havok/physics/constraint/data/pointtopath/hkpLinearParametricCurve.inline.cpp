// The inline functions and templates of headers that the original's compiler wrote out for hkpLinearParametricCurve.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpLinearParametricCurve;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/physics/constraint/data/pointtopath/hkplinearparametriccurve.h"
#include "havok/physics/constraint/data/pointtopath/hkpparametriccurve.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_hkToIntFast)(const float) = &hkMath::hkToIntFast;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
