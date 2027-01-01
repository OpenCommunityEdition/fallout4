// The inline functions and templates of headers that the original's compiler wrote out for hkpSimpleConstraintUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkSimdFloat32 const hkMatrix3f::getElement<1, 1>() const;
template hkSimdFloat32 const hkMatrix3f::getElement<1, 2>() const;
template hkSimdFloat32 const hkMatrix3f::getElement<2, 2>() const;
template hkSimdFloat32 const hkMatrix3f::getElement<3, 1>() const;
template hkSimdFloat32 const hkMatrix3f::getElement<3, 0>() const;
template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)4>(hkSimdFloat32 const &);
template struct Emit<void (hkVector4f::*)(), &hkVector4f::zeroComponent<0>>;
