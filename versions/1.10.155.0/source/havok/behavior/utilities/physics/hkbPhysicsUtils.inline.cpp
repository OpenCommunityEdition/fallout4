// The inline functions and templates of headers that the original's compiler wrote out for hkbPhysicsUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
float (*phkMath_atan2)(const float, const float) = &hkMath::atan2;
#endif
