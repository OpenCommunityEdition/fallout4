// The inline functions and templates of headers that the original's compiler wrote out for hkRotationd.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdDouble64;
class __declspec(dllexport) hkVector4d;

#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hkmatrix3d.h"
#include "havok/common/base/math/quaternion/hkquaterniond.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
__m128d (*phkMath_twoFabs)(const __m128d &) = &hkMath::twoFabs;
template unsigned int hkVector4d::allEqual<3>(hkVector4d const &, hkSimdDouble64 const &) const;
template struct Emit<const hkSimdDouble64 (hkVector4d::*)(const hkVector4d &) const, &hkVector4d::dot<3>>;
template struct Emit<const hkSimdDouble64 (hkVector4d::*)(const hkVector4d &) const, &hkVector4d::dot<4>>;
template hkSimdDouble64 const hkVector4d::lengthInverse<4, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)0>() const;
template hkSimdDouble64 const hkVector4d::lengthSquared<3>() const;
template hkSimdDouble64 const hkVector4d::lengthSquared<4>() const;
template void hkQuaterniond::normalize<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)0>();
template void hkVector4d::normalize<4, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)0>();
template void hkMatrix3d::setColumn<1>(hkVector4d const &);
template void hkMatrix3d::setColumn<2>(hkVector4d const &);
template void hkMatrix3d::setColumn<0>(hkVector4d const &);
template hkSimdDouble64 const hkSimdDouble64::sqrtInverse<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)0>() const;
