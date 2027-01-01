// The inline functions and templates of headers that the original's compiler wrote out for hkpBoxBoxCollisionDetection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpBoxBoxManifold;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template struct Emit<void (hkIntVector::*)(const hkIntVector &), &hkIntVector::setHorizontalMaxS32<3>>;
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)4097>(hkVector4f const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)8721>(hkVector4f const &);
template void hkVector4f::setSqrtInverse<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)0>(hkVector4f const &);
template struct Emit<void (hkVector4f::*)(), &hkVector4f::zeroComponent<2>>;
