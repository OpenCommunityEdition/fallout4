// The inline functions and templates of headers that the original's compiler wrote out for hkbExtrapolatingTransitionEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkQsTransformf;
class __declspec(dllexport) hkbExtrapolatingTransitionEffect;

#include <xmmintrin.h>
#include "havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbextrapolatingtransitioneffect.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
