// The inline functions and templates of headers that the original's compiler wrote out for hkbTwistModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbTwistModifier;

#include "havok/behavior/behavior/modifier/twist/hkbtwistmodifier.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkEnum<hkbTwistModifier::RotationAxisCoordinates, signed char>::hkEnum(hkbTwistModifier::RotationAxisCoordinates);
template hkEnum<hkbTwistModifier::RotationAxisCoordinates, signed char>::hkEnum();
template hkEnum<hkbTwistModifier::SetAngleMethod, signed char>::hkEnum(hkbTwistModifier::SetAngleMethod);
template hkEnum<hkbTwistModifier::SetAngleMethod, signed char>::hkEnum();

#ifdef BETAVERSION
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
