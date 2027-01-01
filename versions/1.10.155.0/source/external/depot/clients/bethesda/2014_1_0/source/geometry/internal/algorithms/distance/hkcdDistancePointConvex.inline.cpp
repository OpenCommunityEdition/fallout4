// The inline functions and templates of headers that the original's compiler wrote out for hkcdDistancePointConvex.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkvector4f.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkVector4f const & hkVector4f::getConstant<38>();
template int hkVector4f::getIndexOfMaxComponent<4>() const;
template void hkVector4f::setHorizontalMax<4>(hkVector4f const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)8451>(hkVector4f const &);
