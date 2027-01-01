// The inline functions and templates of headers that the original's compiler wrote out for hkbGetUpModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbGetUpModifier;

#include <xmmintrin.h>
#include "havok/behavior/behavior/modifier/getup/hkbgetupmodifier.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
