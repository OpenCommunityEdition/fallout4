// The inline functions and templates of headers that the original's compiler wrote out for hknpMotionUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxquaternionf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::addMulSH<1>>;
template void hkArrayUtil::construct<hknpSolverSumVelocity>(hknpSolverSumVelocity *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpSolverVelocity>(hknpSolverVelocity *, int, hkTrait::TraitBool<0>);
template void hkMxVectorf<1>::gatherWithOffset<0>(void const **const);
template void hkMxVectorf<1>::gatherWithOffset<16>(void const **const);
template void hkMxVectorf<1>::gatherWithOffset<96>(void const **const);
template void hkMxVectorf<1>::gatherWithOffset<112>(void const **const);
template hkIntVector const & hkIntVector::getConstant<8>();
