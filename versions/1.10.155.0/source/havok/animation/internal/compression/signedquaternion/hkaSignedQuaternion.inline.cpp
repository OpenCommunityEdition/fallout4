// The inline functions and templates of headers that the original's compiler wrote out for hkaSignedQuaternion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkIntVector;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
template unsigned int hkVector4fComparison::allAreSet<3>() const;
template hkSimdFloat32 const hkSimdFloat32::getConstant<9>();
template hkVector4f const & hkVector4f::getConstant<9>();
template int hkVector4f::getIndexOfMaxAbsComponent<4>() const;
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)306>(hkVector4f const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)786>(hkVector4f const &);
template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)2, (hkMathDivByZeroMode)3>(hkSimdFloat32 const &);
template void hkIntVector::setSelect<2>(hkIntVector const &, hkIntVector const &);
template void hkIntVector::setSelect<5>(hkIntVector const &, hkIntVector const &);
template void hkIntVector::setShiftLeft32<4>(hkIntVector const &);
template void hkIntVector::splatImmediate32<7>();
