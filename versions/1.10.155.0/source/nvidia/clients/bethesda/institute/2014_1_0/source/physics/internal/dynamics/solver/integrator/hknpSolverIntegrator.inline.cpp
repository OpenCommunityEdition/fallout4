// The inline functions and templates of headers that the original's compiler wrote out for hknpSolverIntegrator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/math/vector/mx/hkmxquaternionf.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/solver/integrator/hknpsolverintegrator.h"
#include "havok/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
void (*phkMath_forcePrefetch_128)(const void *) = &hkMath::forcePrefetch<128>;
void (*phkMath_forcePrefetch_16)(const void *) = &hkMath::forcePrefetch<16>;
template void hkMxVectorf_Implementation::addMulSH<2>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::addMulSH<3>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::addMulSH<4>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template unsigned int hkVector4f::allEqualZero<3>(hkSimdFloat32 const &) const;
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

#ifdef BETAVERSION
template void hkMxVectorf_Implementation::addMXV_MXV_MXV<4>(hkVector4f *, hkVector4f const *);
#endif
