// The inline functions and templates of headers that the original's compiler wrote out for hkQuaterniond.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkQuaterniond;
class __declspec(dllexport) hkSimdDouble64;
class __declspec(dllexport) hkVector4d;
class __declspec(dllexport) hkVector4dComparison;

#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/quaternion/hkquaterniond.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"
#include "havok/common/base/math/vector/hkvector4util.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
__m128d (*phkMath_twoFabs)(const __m128d &) = &hkMath::twoFabs;
__m128d (*phkMath_twoSinApproximation)(const __m128d &) = &hkMath::twoSinApproximation;
__m128d (*phkMath_twoSinCosApproximation)(const __m128d &) = &hkMath::twoSinCosApproximation;
template struct Emit<const hkSimdDouble64 (hkVector4d::*)(const hkVector4d &) const, &hkVector4d::dot<2>>;
template hkSimdDouble64 const hkSimdDouble64::getConstant<18>();
template hkSimdDouble64 const hkSimdDouble64::getConstant<35>();
template struct Emit<const hkSimdDouble64 (hkVector4d::*)() const, &hkVector4d::horizontalMax<3>>;
template hkSimdDouble64 const hkVector4d::lengthInverse<3, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>() const;
template hkSimdDouble64 const hkVector4d::lengthInverse<4, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>() const;
template hkSimdDouble64 const hkVector4d::lengthSquared<2>() const;
template void hkVector4d::normalize<3, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>();
template void hkVector4d::normalize<3>();
template void hkVector4d::normalize<4, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>();
template void hkVector4d::normalize<4>();
template void hkVector4dComparison::set<7>();
template void hkVector4d::setHorizontalMax<3>(hkVector4d const &);
template struct Emit<void (hkVector4d::*)(const hkVector4d &), &hkVector4d::setNeg<1>>;
template void hkVector4d::setPermutation<(hkVectorPermutation::Permutation)4147>(hkVector4d const &);
template void hkVector4d::setPermutation<(hkVectorPermutation::Permutation)4611>(hkVector4d const &);
template void hkVector4d::setPermutation<(hkVectorPermutation::Permutation)8211>(hkVector4d const &);
template void hkVector4d::setPermutation<(hkVectorPermutation::Permutation)8963>(hkVector4d const &);
template hkSimdDouble64 const hkSimdDouble64::sqrtInverse<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>() const;
template struct Emit<void (*)(const hkSimdDouble64 &, hkSimdDouble64 &, hkSimdDouble64 &), &hkVector4UtilImpl<double>::sinCosApproximation>;
