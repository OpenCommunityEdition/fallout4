// The inline functions and templates of headers that the original's compiler wrote out for BSOffsetAnimationGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSOffsetAnimationGenerator;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/behavior/custom/generator/bsoffsetanimation/bsoffsetanimationgenerator.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
