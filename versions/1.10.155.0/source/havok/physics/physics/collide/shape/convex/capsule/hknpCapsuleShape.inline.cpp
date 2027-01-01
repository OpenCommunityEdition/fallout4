// The inline functions and templates of headers that the original's compiler wrote out for hknpCapsuleShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkSimdFloat32 const hkVector4f::dot<2>(hkVector4f const &) const;
template hkSimdFloat32 const hkVector4f::lengthSquared<2>() const;
