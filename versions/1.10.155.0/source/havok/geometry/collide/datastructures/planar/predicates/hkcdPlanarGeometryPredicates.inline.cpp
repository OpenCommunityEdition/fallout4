// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometryPredicates.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdDouble64;
class __declspec(dllexport) hkIntVector;

#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#ifdef BETAVERSION
#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkVector4d const & hkVector4d::getConstant<33>();
template struct Emit<const hkSimdDouble64 (hkVector4d::*)() const, &hkVector4d::horizontalMax<4>>;
template struct Emit<const hkSimdDouble64 (hkVector4d::*)() const, &hkVector4d::horizontalMin<4>>;
template struct Emit<const hkVector4dComparison (hkVector4dComparison::*)() const, &hkVector4dComparison::horizontalOr<3>>;
template void hkVector4dComparison::set<6>();
template void hkVector4dComparison::set<9>();
template struct Emit<void (hkVector4fComparison::*)(const hkVector4fComparison &, const hkVector4fComparison &), &hkVector4fComparison::setSelect<1>>;
template void hkVector4fComparison::setSelect<4>(hkVector4fComparison const &, hkVector4fComparison const &);
template void hkIntVector::setShiftRight32<2>(hkIntVector const &);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128d (*phkMath_twoFabs)(const __m128d &) = &hkMath::twoFabs;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
__int64 (*phkMath_abs___int64)(__int64) = &hkMath::abs<__int64>;
#endif
