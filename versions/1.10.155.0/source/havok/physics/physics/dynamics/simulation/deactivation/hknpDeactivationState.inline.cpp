// The inline functions and templates of headers that the original's compiler wrote out for hknpDeactivationState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpDeactivationState;
class __declspec(dllexport) hkIntVector;
class __declspec(dllexport) hknpDeactivationStateUtil;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/util/hknpdeactivationstateutil.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
unsigned int (*phkMath_max2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::max2<unsigned int, unsigned int>;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template hkSimdFloat32 const hkVector4f::lengthInverse<3, (hkMathAccuracyMode)2, (hkMathNegSqrtMode)1>() const;
template void hkIntVector::loadNotAligned<1>(unsigned int const *);
template void hkVector4f::normalize<3, (hkMathAccuracyMode)2, (hkMathNegSqrtMode)1>();
template void hkSimdFloat32::setDiv<(hkMathAccuracyMode)2, (hkMathDivByZeroMode)0>(hkSimdFloat32 const &, hkSimdFloat32 const &);
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)4656>(hkIntVector const &);
template void hkIntVector::setShiftLeft32<10>(hkIntVector const &);
template void hkIntVector::setShiftLeft32<16>(hkIntVector const &);
template void hkIntVector::setShiftLeft32<20>(hkIntVector const &);
template void hkIntVector::setShiftRight32<20>(hkIntVector const &);
template void hkIntVector::setShiftRight32<23>(hkIntVector const &);
template void hkIntVector::setShiftRightS32<16>(hkIntVector const &);
template hkSimdFloat32 const hkSimdFloat32::sqrtInverse<(hkMathAccuracyMode)2, (hkMathNegSqrtMode)1>() const;
template void hkIntVector::store<1>(unsigned int *) const;
template void hkIntVector::storeNotAligned<1>(unsigned int *) const;
