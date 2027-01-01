// The inline functions and templates of headers that the original's compiler wrote out for hkQuaternionf.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4util.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkSimdFloat32 const hkSimdFloat32::getConstant<50>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<54>();
template int hkVector4f::getIndexOfMaxAbsComponent<3>() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
__m128 (*phkMath_quadSinApproximation)(const __m128 &) = &hkMath::quadSinApproximation;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
__m128 (*phkMath_quadSinCosApproximation)(const __m128 &) = &hkMath::quadSinCosApproximation;
template unsigned int hkVector4f::isOk<4>() const;
template struct Emit<void (*)(const hkSimdFloat32 &, hkSimdFloat32 &, hkSimdFloat32 &), &hkVector4UtilImpl<float>::sinCosApproximation>;
#endif
