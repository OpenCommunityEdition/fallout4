// The inline functions and templates of headers that the original's compiler wrote out for hknpCvxCollisionProcessHelper.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h"
#ifdef BETAVERSION
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskdata.h"
#endif

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
