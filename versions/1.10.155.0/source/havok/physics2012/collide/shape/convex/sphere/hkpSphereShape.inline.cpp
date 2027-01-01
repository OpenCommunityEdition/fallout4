// The inline functions and templates of headers that the original's compiler wrote out for hkpSphereShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkFourTransposedPointsf;
class __declspec(dllexport) hkpSphereShape;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/source/common/base/math/vector/hkfourtransposedpointsf.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
