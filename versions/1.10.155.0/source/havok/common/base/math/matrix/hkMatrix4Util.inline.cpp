// The inline functions and templates of headers that the original's compiler wrote out for hkMatrix4Util.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/matrix/hkmatrix4d.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkVector4d const & hkMatrix4d::getColumn<1>() const;
template hkVector4d const & hkMatrix4d::getColumn<2>() const;
template hkVector4d const & hkMatrix4d::getColumn<3>() const;
template hkVector4d const & hkMatrix4d::getColumn<0>() const;
template struct Emit<const hkSimdDouble64 (hkVector4d::*)() const, &hkVector4d::horizontalAdd<4>>;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
