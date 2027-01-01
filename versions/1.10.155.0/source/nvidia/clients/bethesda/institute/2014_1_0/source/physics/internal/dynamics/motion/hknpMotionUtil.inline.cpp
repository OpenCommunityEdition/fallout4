// The inline functions and templates of headers that the original's compiler wrote out for hknpMotionUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpBodyBreachedExpandedAabbEvent;
struct __declspec(dllexport) hknpBodyExitedBroadPhaseEvent;
struct __declspec(dllexport) hkAabb16;
class __declspec(dllexport) hknpSolverSumVelocity;
class __declspec(dllexport) hknpMotionPropertiesLibrary;
class __declspec(dllexport) hknpSpaceSplitter;
class __declspec(dllexport) hknpSingleCellSpaceSplitter;
class __declspec(dllexport) hknpSolverVelocity;
class __declspec(dllexport) hknpMotion;
class __declspec(dllexport) hkIntVector;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hknpBodyManager;
class __declspec(dllexport) hknpMotionManager;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxquaternionf.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.inl"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxunroll.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.inl"
#include "havok/common/base/math/vector/mx/hkmxvectorfutil.inl"
#include "havok/common/base/math/vector/mx/hkmxvectorutil.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/internal/dynamics/motion/hknpinternalmotionutil.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.inl"
#include "havok/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::addMulSH<1>>;
template void hkCheckDeterminismUtil::checkMt<hkAabb>(int, hkAabb const &);
template void hkArrayUtil::construct<hknpSolverSumVelocity>(hknpSolverSumVelocity *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpSolverVelocity>(hknpSolverVelocity *, int, hkTrait::TraitBool<0>);
template void hkMxVectorf<1>::gatherWithOffset<0>(void const **const);
template void hkMxVectorf<1>::gatherWithOffset<16>(void const **const);
template void hkMxVectorf<1>::gatherWithOffset<96>(void const **const);
template void hkMxVectorf<1>::gatherWithOffset<112>(void const **const);
template hkIntVector const & hkIntVector::getConstant<8>();
template hkVector4f const & hkVector4f::getConstant<36>();
template void hknpSolverSumVelocity::getVelocities<hkMxVector<1>>(hknpSolverSumVelocity const **const, hkMxVector<1> &, hkMxVector<1> &);
template hkSimdFloat32 const hkVector4f::lengthInverse<4, (hkMathAccuracyMode)0, (hkMathNegSqrtMode)0>() const;
template void hkVector4f::load<1>(hkHalf const *);
template void hkVector4f::load<3>(hkHalf const *);
template void hkMxVectorf<1>::load<4>(float const *);
template struct Emit<void (*)(hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::mulSH<1>>;
template void hkMxVectorf<1>::normalize<4, (hkMathAccuracyMode)0, (hkMathNegSqrtMode)1>();
template void hkMxVectorf<1>::normalize<4, (hkMathAccuracyMode)0, (hkMathNegSqrtMode)0>();
template void hkVector4f::normalize<4, (hkMathAccuracyMode)0, (hkMathNegSqrtMode)0>();
template struct Emit<void (*)(const hkTransformf *, const hkVector4f *, hkVector4f *), &hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateDirH<1>>;
template void hkMxVectorUtil::rotateDirection<1>(hkTransformf const *, hkMxVectorf<1> const &, hkMxVectorf<1> &);
template void hkMxVectorf<1>::scatter<64>(hkVector4f *) const;
template void hkMxVectorf<1>::scatterWithOffset<0>(void **const) const;
template void hkMxVectorf<1>::scatterWithOffset<16>(void **const) const;
template void hkMxSinglef<1>::setConstant<3>();
template void hkMxRealf<1>::setDot<3>(hkMxVectorf<1> const &, hkMxVectorf<1> const &);
template struct Emit<void (*)(hkQuaternionf *, const hkQuaternionf *, const hkQuaternionf *), &hkMxQuaternionf_Implementation::setMulInverseQH<1>>;
template struct Emit<void (*)(hkQuaternionf *, const hkQuaternionf *, const hkQuaternionf *), &hkMxQuaternionf_Implementation::setMulQH<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::setMulSH<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setSubH<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::setWSH<1>>;
template hkSimdFloat32 const hkSimdFloat32::sqrtInverse<(hkMathAccuracyMode)0, (hkMathNegSqrtMode)0>() const;
template void hknpSolverVelocity_Implementation::GetVelocitiesAction2<hknpSolverSumVelocity, hkMxVector<1>>::step<0>();
template void hkMxUnroller<1, 1, 1>::step<hknpSolverVelocity_Implementation::GetVelocitiesAction2<hknpSolverSumVelocity, hkMxVector<1>>>(hknpSolverVelocity_Implementation::GetVelocitiesAction2<hknpSolverSumVelocity, hkMxVector<1>> &);
template void hkMxUnroller<0, 1, 1>::step<hknpSolverVelocity_Implementation::GetVelocitiesAction2<hknpSolverSumVelocity, hkMxVector<1>>>(hknpSolverVelocity_Implementation::GetVelocitiesAction2<hknpSolverSumVelocity, hkMxVector<1>> &);
template hknpSolverVelocity_Implementation::GetVelocitiesAction2<hknpSolverSumVelocity, hkMxVector<1>>::GetVelocitiesAction2(hknpSolverSumVelocity const **, hkMxVector<1> &, hkMxVector<1> &);
template void hkArrayBase<hknpSolverSumVelocity>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hknpSolverVelocity>::_setSize(hkMemoryAllocator &, int);
template void hkMxVectorf<1>::addMul(hkMxVectorf<1> const &, hkMxSinglef<1> const &);
template void hkMxVectorUtil::hkMxVectorfUtil_Implementation::gather3WComponentsH<0, 0>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<1, 0>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<1, 16>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<1, 96>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<1, 112>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<0, 0>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<0, 16>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<0, 96>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::gatherWithOffsetH<0, 112>::apply(hkVector4f *, void const **);
template void hkMxVectorf_Implementation::loadRH<1, 4>::apply(hkVector4f *, float const *);
template void hkMxVectorf_Implementation::scatterH<1, 64>::apply(hkVector4f const *, hkVector4f *);
template void hkMxVectorf_Implementation::scatterWithOffsetH<1, 0>::apply(hkVector4f const *, void **);
template void hkMxVectorf_Implementation::scatterWithOffsetH<1, 16>::apply(hkVector4f const *, void **);
template void hkMxRealf_Implementation::setDotVHR<1, 3>::apply(hkSimdFloat32 *, hkVector4f const *, hkVector4f const *);
template hknpMotionId const * hkArrayBase<hknpMotionId>::begin() const;
template hknpMotionProperties const * hkArrayBase<hknpMotionProperties>::begin() const;
template hknpSolverSumVelocity * hkArrayBase<hknpSolverSumVelocity>::begin();
template hknpSolverVelocity * hkArrayBase<hknpSolverVelocity>::begin();
template unsigned int hkFlags<hknpMotionProperties::FlagsEnum, unsigned int>::get() const;
template int hkArrayBase<hknpMotionId>::getSize() const;
template void hkMxVectorf<1>::mul(hkMxSinglef<1> const &);
template void hkMxVectorf<1>::setMul(hkMxVectorf<1> const &, hkMxSinglef<1> const &);
template void hkMxQuaternionf<1>::setMulInverseQ(hkMxQuaternionf<1> const &, hkMxQuaternionf<1> const &);
template void hkMxQuaternionf<1>::setMulQ(hkMxQuaternionf<1> const &, hkMxQuaternionf<1> const &);
template void hkMxSinglef<1>::setSimdReal(hkSimdFloat32 const &);
template void hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hknpSolverVelocity, hkContainerHeapAllocator>::setSize(int);
template void hkMxVectorf<1>::setSub(hkMxVectorf<1> const &, hkMxVectorf<1> const &);
template void hkMxSinglef<1>::setVector(hkVector4f const &);
template void hkMxVectorf<1>::setW(hkMxSinglef<1> const &);
template struct Emit<void (hkMxRealf<1>::*)(hkVector4f &) const, &hkMxRealf<1>::storePacked>;

template void const * hkAddByteOffsetConst<void>(void const *, __int64);
