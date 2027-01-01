// The inline functions and templates of headers that the original's compiler wrote out for hkaQuantizedQuaternion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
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

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkIntVector const & hkIntVector::getConstant<3>();
template hkIntVector const & hkIntVector::getConstant<7>();
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)306>(hkIntVector const &);
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)561>(hkIntVector const &);
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)12306>(hkIntVector const &);
template struct Emit<void (hkIntVector::*)(const hkIntVector &, const hkIntVector &), &hkIntVector::setSelect<3>>;
template void hkIntVector::setShiftLeft16<1>(hkIntVector const &);
template void hkIntVector::setShiftLeft16<15>(hkIntVector const &);
template void hkIntVector::setShiftRight16<15>(hkIntVector const &);
template void hkVector4f::setSqrt<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)0>(hkVector4f const &);
