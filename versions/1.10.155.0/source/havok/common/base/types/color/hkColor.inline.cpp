// The inline functions and templates of headers that the original's compiler wrote out for hkColor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkPseudoRandomGenerator;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"

int (*phkMath_hkToIntFast)(const float) = &hkMath::hkToIntFast;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
float (*phkMath_floor)(const float) = &hkMath::floor;
