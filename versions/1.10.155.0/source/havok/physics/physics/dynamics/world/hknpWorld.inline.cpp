// The inline functions and templates of headers that the original's compiler wrote out for hknpWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/source/physics/physics/hknptypes.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template void hkBlockStreamBase::LinkedRange::appendPersistentRange<hkBlockStreamBase::LinkedRange>(hkBlockStreamBase::LinkedRange *);
template void hkArrayUtil::construct<hkTaskGraph::TaskInfo>(hkTaskGraph::TaskInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpDeactivationState>(hknpDeactivationState *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkBlockStreamBase::LinkedRange>(hkBlockStreamBase::LinkedRange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> *, int, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkBlockStreamBase::Block *>(hkBlockStreamBase::Block **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkTaskGraph::Dependency>(hkTaskGraph::Dependency *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkTaskGraph::TaskInfo>(hkTaskGraph::TaskInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMassElement>(hkMassElement *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpDeactivationState>(hknpDeactivationState *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkBlockStreamBase::LinkedRange>(hkBlockStreamBase::LinkedRange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpCollisionCacheRange>(hknpCollisionCacheRange *, int, hkTrait::TraitBool<0>);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
#endif
