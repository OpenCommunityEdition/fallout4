// The inline functions and templates of headers that the original's compiler wrote out for hkMatrix4Util.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix4d;
class __declspec(dllexport) hkVector4d;
class __declspec(dllexport) hkSimdDouble64;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hkmatrix4d.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkVector4d const & hkMatrix4d::getColumn<1>() const;
template hkVector4d const & hkMatrix4d::getColumn<2>() const;
template hkVector4d const & hkMatrix4d::getColumn<3>() const;
template hkVector4d const & hkMatrix4d::getColumn<0>() const;
template struct Emit<const hkSimdDouble64 (hkVector4d::*)() const, &hkVector4d::horizontalAdd<4>>;
template void hkVector4dComparison::set<5>();
template void hkVector4dComparison::set<10>();
template void hkVector4d::setPermutation<(hkVectorPermutation::Permutation)4656>(hkVector4d const &);
template void hkVector4d::setPermutation<(hkVectorPermutation::Permutation)8961>(hkVector4d const &);
template void hkVector4d::setPermutation<(hkVectorPermutation::Permutation)12306>(hkVector4d const &);
template void hkSimdDouble64::setReciprocal<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)0>(hkSimdDouble64 const &);
