// The inline functions and templates of headers that the original's compiler wrote out for hkMatrix4Util.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/matrix/hkmatrix4d.h"
#include "havok/common/base/math/vector/hkvector4d.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkVector4d const & hkMatrix4d::getColumn<1>() const;
template hkVector4d const & hkMatrix4d::getColumn<2>() const;
template hkVector4d const & hkMatrix4d::getColumn<3>() const;
template hkVector4d const & hkMatrix4d::getColumn<0>() const;
