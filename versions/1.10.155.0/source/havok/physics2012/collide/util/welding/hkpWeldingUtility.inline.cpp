// The inline functions and templates of headers that the original's compiler wrote out for hkpWeldingUtility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.inl"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template struct Emit<void (*)(hkVector4f *, const hkSimdFloat32 *, const hkVector4f *), &hkMxVectorf_Implementation::addMulSHR2<1>>;
template void hkMxVectorf_Implementation::addMulSHR2<2>(hkVector4f *, hkSimdFloat32 const *, hkVector4f const *);
template void hkMxVectorf_Implementation::addMulSHR2<3>(hkVector4f *, hkSimdFloat32 const *, hkVector4f const *);
template struct Emit<void (*)(hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::addSH<1>>;
template void hkMxVectorf_Implementation::addSH<2>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf_Implementation::addSH<3>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf<3>::dot<3>(hkMxVectorf<3> const &, hkMxRealf<3> &) const;
template hkVector4f const & hkMxVectorf<3>::getVector<1>() const;
template hkVector4f const & hkMxVectorf<3>::getVector<0>() const;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::leftCH<1>>;
template void hkMxVectorf_Implementation::leftCH<2>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::mulSHR<2>(hkVector4f *, hkSimdFloat32 const *);
template void hkMxVectorf_Implementation::mulSHR<3>(hkVector4f *, hkSimdFloat32 const *);
template void hkMxVectorf<3>::normalize<3, (hkMathAccuracyMode)0, (hkMathNegSqrtMode)1>();
template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::rightCH<1>>;
template void hkMxVectorf_Implementation::rightCH<2>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setCrossH<2>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setCrossH<3>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setSubH<2>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setSubH<3>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template struct Emit<void (*)(hkVector4f *), &hkMxVectorf_Implementation::setZeroH<1>>;
template void hkMxVectorf_Implementation::setZeroH<2>(hkVector4f *);
template void hkMxVectorf_Implementation::setZeroH<3>(hkVector4f *);
template void hkMxVectorf<3>::add(hkMxSinglef<3> const &);
template void hkMxVectorf<3>::addMul(hkMxRealf<3> const &, hkMxVectorf<3> const &);
template void hkMxVectorf_Implementation::dotH<2, 3>::apply(hkVector4f const *, hkVector4f const *, hkSimdFloat32 *);
template void hkMxVectorf_Implementation::dotH<3, 3>::apply(hkVector4f const *, hkVector4f const *, hkSimdFloat32 *);
template void hkMxVectorf_Implementation::revertH<1, 2>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::revertH<2, 1>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::revertH<3, 0>::apply(hkVector4f *, hkVector4f const *);
template hkVector4f const & hkMxSinglef<3>::getVector() const;
template void hkMxVectorf<3>::mul(hkMxRealf<3> const &);
template void hkMxVectorf<3>::setMul(hkMxVectorf<3> const &, hkMxSinglef<3> const &);
template void hkMxVectorf<3>::setSub(hkMxVectorf<3> const &, hkMxVectorf<3> const &);
template void hkMxVectorf<3>::setZero();
