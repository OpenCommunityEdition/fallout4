// The inline functions and templates of headers that the original's compiler wrote out for hknpSolverIntegrator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpLinearIntegrationClippedEvent;
class __declspec(dllexport) hknpSolverSumVelocity;
class __declspec(dllexport) hkSimdFloat32;

#include <xmmintrin.h>
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/math/vector/mx/hkmxmaskf.h"
#include "havok/common/base/math/vector/mx/hkmxquaternionf.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.inl"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxunroll.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.inl"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/motion/hknpinternalmotionutil.h"
#include "havok/physics/internal/dynamics/solver/integrator/hknpsolverintegrator.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.inl"
#include "havok/source/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/source/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
void (*phkMath_forcePrefetch_128)(const void *) = &hkMath::forcePrefetch<128>;
void (*phkMath_forcePrefetch_16)(const void *) = &hkMath::forcePrefetch<16>;
template void hkMxVectorf_Implementation::addMulSH<2>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::addMulSH<3>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::addMulSH<4>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template unsigned int hkVector4f::allEqualZero<3>(hkSimdFloat32 const &) const;
template void hkCheckDeterminismUtil::checkMtCrc<hknpSolverSumVelocity>(int, hknpSolverSumVelocity const *, int, int *);
template void hkCheckDeterminismUtil::checkMtCrc<hknpSolverVelocity>(int, hknpSolverVelocity const *, int, int *);
template struct Emit<void (*)(const hkSimdFloat32 *, const hkSimdFloat32 *, hkVector4fComparison *), &hkMxRealf_Implementation::compareGreaterThanHR<1>>;
template void hkMxRealf_Implementation::compareGreaterThanHR<2>(hkSimdFloat32 const *, hkSimdFloat32 const *, hkVector4fComparison *);
template void hkMxRealf_Implementation::compareGreaterThanHR<3>(hkSimdFloat32 const *, hkSimdFloat32 const *, hkVector4fComparison *);
template void hkMxRealf_Implementation::compareGreaterThanHR<4>(hkSimdFloat32 const *, hkSimdFloat32 const *, hkVector4fComparison *);
template void hkMxVectorf<4>::gather<32>(hkVector4f const *__restrict);
template void hkMxVectorf<4>::gatherWithOffset<0>(void const **const);
template void hkMxRealf<4>::gatherWithOffset<16>(void const **const);
template void hkMxVectorf<4>::gatherWithOffset<16>(void const **const);
template void hkMxRealf<4>::gatherWithOffset<20>(void const **const);
template void hkMxRealf<4>::gatherWithOffset<24>(void const **const);
template void hkMxRealf<4>::gatherWithOffset<28>(void const **const);
template void hkMxRealf<4>::gatherWithOffset<32>(void const **const);
template void hkMxRealf<4>::gatherWithOffset<36>(void const **const);
template void hkMxVectorf<4>::gatherWithOffset<64>(void const **const);
template void hknpSolverSumVelocity::getAngularVelocities<hkMxVector<4>>(hknpSolverSumVelocity const *, hkMxVector<4> &);
template void hknpSolverVelocity::getAngularVelocities<hkMxVector<4>>(hknpSolverVelocity const *, hkMxVector<4> &);
template void hknpSolverSumVelocity::getLinearVelocities<hkMxVector<4>>(hknpSolverSumVelocity const *, hkMxVector<4> &);
template void hknpSolverVelocity::getLinearVelocities<hkMxVector<4>>(hknpSolverVelocity const *, hkMxVector<4> &);
template hkVector4f * hkAddByteOffset<hkVector4f>(hkVector4f *, __int64);
template hkVector4f const * hkAddByteOffsetConst<hkVector4f>(hkVector4f const *, __int64);
template void hkMxVectorf<4>::horizontalMin<3>(hkVector4f &) const;
template struct Emit<void (*)(hkSimdFloat32 *, const hkSimdFloat32 *), &hkMxRealf_Implementation::mulHR<1>>;
template void hkMxRealf_Implementation::mulHR<2>(hkSimdFloat32 *, hkSimdFloat32 const *);
template void hkMxRealf_Implementation::mulHR<3>(hkSimdFloat32 *, hkSimdFloat32 const *);
template void hkMxRealf_Implementation::mulHR<4>(hkSimdFloat32 *, hkSimdFloat32 const *);
template void hkMxVectorf<4>::normalize<4, (hkMathAccuracyMode)0, (hkMathNegSqrtMode)0>();
template struct Emit<void (*)(const hkVector4f *, const hkVector4f *, hkVector4fComparison *), &hkMxVectorf_Implementation::notEqualCH<1>>;
template void hkMxVectorf_Implementation::notEqualCH<2>(hkVector4f const *, hkVector4f const *, hkVector4fComparison *);
template void hkMxVectorf_Implementation::notEqualCH<3>(hkVector4f const *, hkVector4f const *, hkVector4fComparison *);
template void hkMxVectorf_Implementation::notEqualCH<4>(hkVector4f const *, hkVector4f const *, hkVector4fComparison *);
template void hkMxVectorf<4>::scatter<128>(hkVector4f *, int const *) const;
template void hkMxVectorf<4>::scatterWithOffset<0>(void **const) const;
template void hkMxVectorf<4>::scatterWithOffset<16>(void **const) const;
template struct Emit<void (*)(hkSimdFloat32 *, const hkSimdFloat32 &), &hkMxRealf_Implementation::setBCHRS<1>>;
template void hkMxRealf_Implementation::setBCHRS<2>(hkSimdFloat32 *, hkSimdFloat32 const &);
template void hkMxRealf_Implementation::setBCHRS<3>(hkSimdFloat32 *, hkSimdFloat32 const &);
template void hkMxRealf_Implementation::setBCHRS<4>(hkSimdFloat32 *, hkSimdFloat32 const &);
template struct Emit<void (*)(hkSimdFloat32 *, const hkSimdFloat32 &), &hkMxRealf_Implementation::setConstHR<1>>;
template void hkMxRealf_Implementation::setConstHR<2>(hkSimdFloat32 *, hkSimdFloat32 const &);
template void hkMxRealf_Implementation::setConstHR<3>(hkSimdFloat32 *, hkSimdFloat32 const &);
template void hkMxRealf_Implementation::setConstHR<4>(hkSimdFloat32 *, hkSimdFloat32 const &);
template void hkMxRealf<4>::setConstant<3>();
template void hkMxSinglef<4>::setConstant<3>();
template void hkMxSinglef<4>::setConstant<35>();
template void hkMxVectorf<4>::setDiv<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)0>(hkMxVectorf<4> const &, hkMxVectorf<4> const &);
template void hkVector4f::setDiv<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)0>(hkVector4f const &, hkVector4f const &);
template void hkMxRealf<4>::setDot<3>(hkMxVectorf<4> const &, hkMxVectorf<4> const &);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::setMaxSH<1>>;
template void hkMxVectorf_Implementation::setMaxSH<2>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setMaxSH<3>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setMaxSH<4>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setMinH<1>>;
template void hkMxVectorf_Implementation::setMinH<2>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setMinH<3>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setMinH<4>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template struct Emit<void (*)(hkSimdFloat32 *, const hkSimdFloat32 *, const hkSimdFloat32 *), &hkMxRealf_Implementation::setMinHR<1>>;
template void hkMxRealf_Implementation::setMinHR<2>(hkSimdFloat32 *, hkSimdFloat32 const *, hkSimdFloat32 const *);
template void hkMxRealf_Implementation::setMinHR<3>(hkSimdFloat32 *, hkSimdFloat32 const *, hkSimdFloat32 const *);
template void hkMxRealf_Implementation::setMinHR<4>(hkSimdFloat32 *, hkSimdFloat32 const *, hkSimdFloat32 const *);
template struct Emit<void (*)(hkSimdFloat32 *, const hkSimdFloat32 *, const hkSimdFloat32 *), &hkMxRealf_Implementation::setMulHR<1>>;
template void hkMxRealf_Implementation::setMulHR<2>(hkSimdFloat32 *, hkSimdFloat32 const *, hkSimdFloat32 const *);
template void hkMxRealf_Implementation::setMulHR<3>(hkSimdFloat32 *, hkSimdFloat32 const *, hkSimdFloat32 const *);
template void hkMxRealf_Implementation::setMulHR<4>(hkSimdFloat32 *, hkSimdFloat32 const *, hkSimdFloat32 const *);
template void hkMxQuaternionf_Implementation::setMulQH<2>(hkQuaternionf *, hkQuaternionf const *, hkQuaternionf const *);
template void hkMxQuaternionf_Implementation::setMulQH<3>(hkQuaternionf *, hkQuaternionf const *, hkQuaternionf const *);
template void hkMxQuaternionf_Implementation::setMulQH<4>(hkQuaternionf *, hkQuaternionf const *, hkQuaternionf const *);
template struct Emit<void (*)(hkVector4f *, const hkSimdFloat32 *, const hkVector4f *), &hkMxVectorf_Implementation::setMulSHR2<1>>;
template void hkMxVectorf_Implementation::setMulSHR2<2>(hkVector4f *, hkSimdFloat32 const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setMulSHR2<3>(hkVector4f *, hkSimdFloat32 const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setMulSHR2<4>(hkVector4f *, hkSimdFloat32 const *, hkVector4f const *);
template void hkMxVectorf<4>::setNeg<4>(hkMxVectorf<4> const &);
template void hkMxRealf<4>::setSqrtInverse<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>(hkMxRealf<4> const &);
template void hkMxVectorf_Implementation::setSubH<2>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setSubH<3>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setSubH<4>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template struct Emit<void (*)(hkSimdFloat32 *, const hkSimdFloat32 *, const hkSimdFloat32 *), &hkMxRealf_Implementation::setSubHR<1>>;
template void hkMxRealf_Implementation::setSubHR<2>(hkSimdFloat32 *, hkSimdFloat32 const *, hkSimdFloat32 const *);
template void hkMxRealf_Implementation::setSubHR<3>(hkSimdFloat32 *, hkSimdFloat32 const *, hkSimdFloat32 const *);
template void hkMxRealf_Implementation::setSubHR<4>(hkSimdFloat32 *, hkSimdFloat32 const *, hkSimdFloat32 const *);
template void hkMxVectorf<2>::setVector<1>(hkVector4f const &);
template void hkMxVectorf<8>::setVector<1>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<1>(hkVector4f const &);
template void hkMxVectorf<8>::setVector<2>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<2>(hkVector4f const &);
template void hkMxVectorf<8>::setVector<3>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<3>(hkVector4f const &);
template void hkMxVectorf<8>::setVector<4>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<4>(hkVector4f const &);
template void hkMxVectorf<8>::setVector<5>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<5>(hkVector4f const &);
template void hkMxVectorf<8>::setVector<6>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<6>(hkVector4f const &);
template void hkMxVectorf<8>::setVector<7>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<7>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<8>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<9>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<10>(hkVector4f const &);
template void hkMxVectorf<2>::setVector<0>(hkVector4f const &);
template void hkMxVectorf<8>::setVector<0>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<0>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<11>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<12>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<13>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<14>(hkVector4f const &);
template void hkMxVectorf<16>::setVector<15>(hkVector4f const &);
template void hkMxVectorf_Implementation::setWSH<2>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf_Implementation::setWSH<3>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf_Implementation::setWSH<4>(hkVector4f *, hkVector4f const &);
template void hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>>::step<1>();
template void hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>>::step<1>();
template void hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>>::step<2>();
template void hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>>::step<2>();
template void hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>>::step<3>();
template void hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>>::step<3>();
template void hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>>::step<0>();
template void hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>>::step<0>();
template void hkMxUnroller<1, 4, 1>::step<hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>>>(hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>> &);
template void hkMxUnroller<2, 4, 1>::step<hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>>>(hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>> &);
template void hkMxUnroller<3, 4, 1>::step<hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>>>(hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>> &);
template void hkMxUnroller<4, 4, 1>::step<hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>>>(hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>> &);
template void hkMxUnroller<0, 4, 1>::step<hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>>>(hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>> &);
template void hkMxUnroller<1, 4, 1>::step<hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>>>(hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>> &);
template void hkMxUnroller<2, 4, 1>::step<hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>>>(hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>> &);
template void hkMxUnroller<3, 4, 1>::step<hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>>>(hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>> &);
template void hkMxUnroller<4, 4, 1>::step<hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>>>(hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>> &);
template void hkMxUnroller<0, 4, 1>::step<hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>>>(hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>> &);
template void hkMxVectorf<4>::zeroComponent<3>();
template hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverSumVelocity, hkMxVector<4>>::GetAngularVelocityAction1(hknpSolverSumVelocity const *, hkMxVector<4> &);
template hknpSolverVelocity_Implementation::GetAngularVelocityAction1<hknpSolverVelocity, hkMxVector<4>>::GetAngularVelocityAction1(hknpSolverVelocity const *, hkMxVector<4> &);
template void hkMxVectorf<4>::operator=(hkMxVectorf<4> const &);
template struct EmitConversion<hkPadSpu<hkIntSpaceUtil const *>, hkIntSpaceUtil const *>;
template hkIntSpaceUtil const * hkPadSpu<hkIntSpaceUtil const *>::operator->() const;
template hknpSpaceSplitter const * hkPadSpu<hknpSpaceSplitter const *>::operator->() const;
template void hkMxVectorf<4>::addMul(hkMxVectorf<4> const &, hkMxSinglef<4> const &);
template struct Emit<void (hknpSpaceSplitterData::Int64Vector4::*)(const hkIntVector &, int), &hknpSpaceSplitterData::Int64Vector4::addMul>;
template void hkMxVectorf_Implementation::gatherH<1, 32>::apply(hkVector4f *, hkVector4f const *__restrict);
template void hkMxVectorf_Implementation::gatherH<2, 32>::apply(hkVector4f *, hkVector4f const *__restrict);
template void hkMxVectorf_Implementation::gatherH<3, 32>::apply(hkVector4f *, hkVector4f const *__restrict);
template void hkMxVectorf_Implementation::gatherH<4, 32>::apply(hkVector4f *, hkVector4f const *__restrict);
template void hkMxVectorf_Implementation::gatherWithOffsetH<1, 64>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<2, 0>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<2, 16>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<2, 64>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<3, 0>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<3, 16>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<3, 64>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<4, 0>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<4, 16>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<4, 64>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<0, 64>::apply(hkVector4f *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<1, 16>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<1, 20>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<1, 24>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<1, 28>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<1, 32>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<1, 36>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<2, 16>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<2, 20>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<2, 24>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<2, 28>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<2, 32>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<2, 36>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<3, 16>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<3, 20>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<3, 24>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<3, 28>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<3, 32>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<3, 36>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<4, 16>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<4, 20>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<4, 24>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<4, 28>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<4, 32>::apply(hkSimdFloat32 *, void const **);
template void hkMxRealf_Implementation::gatherWithOffsetHR<4, 36>::apply(hkSimdFloat32 *, void const **);
template void hkMxVectorf_Implementation::hMinH<4, 3>::apply(hkMxVectorf<4> const &, hkVector4f &);
template void hkMxVectorf_Implementation::scatterIntH<1, 128>::apply(hkVector4f const *, hkVector4f *, int const *);
template void hkMxVectorf_Implementation::scatterIntH<2, 128>::apply(hkVector4f const *, hkVector4f *, int const *);
template void hkMxVectorf_Implementation::scatterIntH<3, 128>::apply(hkVector4f const *, hkVector4f *, int const *);
template void hkMxVectorf_Implementation::scatterIntH<4, 128>::apply(hkVector4f const *, hkVector4f *, int const *);
template void hkMxVectorf_Implementation::scatterWithOffsetH<2, 0>::apply(hkVector4f const *, void **);
template void hkMxVectorf_Implementation::scatterWithOffsetH<2, 16>::apply(hkVector4f const *, void **);
template void hkMxVectorf_Implementation::scatterWithOffsetH<3, 0>::apply(hkVector4f const *, void **);
template void hkMxVectorf_Implementation::scatterWithOffsetH<3, 16>::apply(hkVector4f const *, void **);
template void hkMxVectorf_Implementation::scatterWithOffsetH<4, 0>::apply(hkVector4f const *, void **);
template void hkMxVectorf_Implementation::scatterWithOffsetH<4, 16>::apply(hkVector4f const *, void **);
template void hkMxRealf_Implementation::setDotVHR<2, 3>::apply(hkSimdFloat32 *, hkVector4f const *, hkVector4f const *);
template void hkMxRealf_Implementation::setDotVHR<3, 3>::apply(hkSimdFloat32 *, hkVector4f const *, hkVector4f const *);
template void hkMxRealf_Implementation::setDotVHR<4, 3>::apply(hkSimdFloat32 *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setNegH<1, 4>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setNegH<2, 4>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setNegH<3, 4>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setNegH<4, 4>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::zeroCompH<4, 3>::apply(hkVector4f *);
template void hkMxRealf<4>::greater(hkMxRealf<4> const &, hkMxMaskf<4> &) const;
template void hkMxRealf<4>::mul(hkMxRealf<4> const &);
template void hkMxVectorf<4>::notEqual(hkMxVectorf<4> const &, hkMxMaskf<4> &) const;
template void hkMxRealf<4>::setBroadcast(hkSimdFloat32 const &);
template void hkMxVectorf<4>::setMax(hkMxVectorf<4> const &, hkMxSinglef<4> const &);
template void hkMxRealf<4>::setMin(hkMxRealf<4> const &, hkMxRealf<4> const &);
template void hkMxVectorf<4>::setMin(hkMxVectorf<4> const &, hkMxVectorf<4> const &);
template void hkMxRealf<4>::setMul(hkMxRealf<4> const &, hkMxRealf<4> const &);
template void hkMxVectorf<4>::setMul(hkMxRealf<4> const &, hkMxVectorf<4> const &);
template void hkMxQuaternionf<4>::setMulQ(hkMxQuaternionf<4> const &, hkMxQuaternionf<4> const &);
template void hkMxRealf<4>::setSub(hkMxRealf<4> const &, hkMxRealf<4> const &);
template void hkMxVectorf<4>::setSub(hkMxVectorf<4> const &, hkMxVectorf<4> const &);
template void hkMxVectorf<4>::setW(hkMxSinglef<4> const &);
template hkBool hkPadSpu<hkBool>::val() const;

template void hkMxVectorf_Implementation::addMXV_MXV_MXV<4>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::mulSH<4>(hkVector4f *, hkVector4f const &);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setAbsMXV_MXV_MXV<1>>;
template void hkMxVectorf_Implementation::setAbsMXV_MXV_MXV<2>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setAbsMXV_MXV_MXV<3>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setAbsMXV_MXV_MXV<4>(hkVector4f *, hkVector4f const *);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setMaxH<1>>;
template void hkMxVectorf_Implementation::setMaxH<2>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setMaxH<3>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setMaxH<4>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setZeroH<4>(hkVector4f *);
template void hkMxVectorf<4>::add(hkMxVectorf<4> const &);
template void hkMxVectorf<4>::mul(hkMxSinglef<4> const &);
template void hkMxVectorf<4>::setAbs(hkMxVectorf<4> const &);
template void hkMxVectorf<4>::setMax(hkMxVectorf<4> const &, hkMxVectorf<4> const &);
template void hkMxVectorf<4>::setZero();
