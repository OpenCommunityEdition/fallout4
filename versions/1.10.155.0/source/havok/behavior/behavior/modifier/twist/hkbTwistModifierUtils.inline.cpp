// The inline functions and templates of headers that the original's compiler wrote out for hkbTwistModifierUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/behavior/behavior/modifier/twist/hkbtwistmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkBool hkEnum<hkbTwistModifier::RotationAxisCoordinates, signed char>::operator==(hkbTwistModifier::RotationAxisCoordinates) const;
template hkBool hkEnum<hkbTwistModifier::SetAngleMethod, signed char>::operator==(hkbTwistModifier::SetAngleMethod) const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
#endif
