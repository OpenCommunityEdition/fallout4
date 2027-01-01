// The inline functions and templates of headers that the original's compiler wrote out for hkbLayerGeneratorUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkQsTransformf;

#include "havok/common/base/math/qstransform/hkqstransformf.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fselectGreaterEqualZero)(float, float, float) = &hkMath::fselectGreaterEqualZero;
short (*phkMath_min2_short_short)(short, short) = &hkMath::min2<short, short>;
#endif
