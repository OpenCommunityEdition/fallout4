// The inline functions and templates of headers that the original's compiler wrote out for hkcdTriangleUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVector4fComparison;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template int hkVector4f::findComponent<3>(hkSimdFloat32 const &) const;
template hkVector4f const & hkVector4f::getConstant<35>();
template void hkVector4f::setDiv<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)4>(hkVector4f const &, hkVector4f const &);
template struct Emit<void (hkVector4f::*)(const hkVector4f &), &hkVector4f::setPermutation<17>>;
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)4610>(hkVector4f const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)8210>(hkVector4f const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)8482>(hkVector4f const &);
