// The inline functions and templates of headers that the original's compiler wrote out for hkbComputeDirectionModifierUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
float (*phkMath_asin)(const float) = &hkMath::asin;
float (*phkMath_atan2)(const float, const float) = &hkMath::atan2;
#endif
