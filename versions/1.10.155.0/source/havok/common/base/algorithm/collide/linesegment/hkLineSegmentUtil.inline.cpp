// The inline functions and templates of headers that the original's compiler wrote out for hkLineSegmentUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkContactPoint;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkSimdFloat32 const hkSimdFloat32::getConstant<21>();
