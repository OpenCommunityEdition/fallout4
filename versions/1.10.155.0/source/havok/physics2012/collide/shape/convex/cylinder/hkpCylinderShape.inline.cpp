// The inline functions and templates of headers that the original's compiler wrote out for hkpCylinderShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpCylinderShape;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_hkToIntFast)(const float) = &hkMath::hkToIntFast;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;


template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)8211>(hkVector4f const &);
template void hkVector4UtilImpl<float>::calculatePerpendicularVector(hkVector4f const &, hkVector4f &);
