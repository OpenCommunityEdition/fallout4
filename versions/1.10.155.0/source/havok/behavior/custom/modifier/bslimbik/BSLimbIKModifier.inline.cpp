// The inline functions and templates of headers that the original's compiler wrote out for BSLimbIKModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSLimbIKModifier;
class __declspec(dllexport) BSILimbIKModifierSingleton;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/behavior/custom/modifier/bslimbik/bsilimbikmodifiersingleton.h"
#include "havok/source/behavior/custom/modifier/bslimbik/bslimbikmodifier.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
