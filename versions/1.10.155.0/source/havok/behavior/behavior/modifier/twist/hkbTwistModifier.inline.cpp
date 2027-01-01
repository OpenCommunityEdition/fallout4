// The inline functions and templates of headers that the original's compiler wrote out for hkbTwistModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbTwistModifier;

#include <xmmintrin.h>
#include "havok/behavior/behavior/modifier/twist/hkbtwistmodifier.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkEnum<hkbTwistModifier::RotationAxisCoordinates, signed char>::hkEnum(hkbTwistModifier::RotationAxisCoordinates);
template hkEnum<hkbTwistModifier::RotationAxisCoordinates, signed char>::hkEnum();
template hkEnum<hkbTwistModifier::SetAngleMethod, signed char>::hkEnum(hkbTwistModifier::SetAngleMethod);
template hkEnum<hkbTwistModifier::SetAngleMethod, signed char>::hkEnum();
