// The inline functions and templates of headers that the original's compiler wrote out for hkaDefaultAnimatedReferenceFrame.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdFloat32;

#include "havok/common/base/math/vector/hksimdfloat32.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_abs_int)(int) = &hkMath::abs<int>;
#endif
