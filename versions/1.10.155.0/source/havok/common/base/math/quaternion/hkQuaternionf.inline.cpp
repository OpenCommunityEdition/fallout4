// The inline functions and templates of headers that the original's compiler wrote out for hkQuaternionf.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkQuaternionf;
class __declspec(dllexport) hkSimdFloat32;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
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
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
__m128 (*phkMath_quadSinApproximation)(const __m128 &) = &hkMath::quadSinApproximation;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
__m128 (*phkMath_quadSinCosApproximation)(const __m128 &) = &hkMath::quadSinCosApproximation;
template hkSimdFloat32 const hkSimdFloat32::getConstant<50>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<54>();
template int hkVector4f::getIndexOfMaxAbsComponent<3>() const;
template unsigned int hkVector4f::isOk<4>() const;
template void hkVector4f::normalize<4, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>();
template void hkVector4f::normalize<4>();
template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)0>(hkSimdFloat32 const &);
template void hkVector4UtilImpl<float>::calculatePerpendicularVector(hkVector4f const &, hkVector4f &);
template struct Emit<void (*)(const hkSimdFloat32 &, hkSimdFloat32 &, hkSimdFloat32 &), &hkVector4UtilImpl<float>::sinCosApproximation>;
template hkSimdFloat32 const hkVector4UtilImpl<float>::toRange(hkSimdFloat32 const &, hkSimdFloat32 const &, hkSimdFloat32 const &, hkSimdFloat32 const &, hkSimdFloat32 &);
template hkSimdFloat32 const hkVector4UtilImpl<float>::toRange(hkSimdFloat32 const &, hkSimdFloat32 const &, hkSimdFloat32 const &, hkSimdFloat32 &);
