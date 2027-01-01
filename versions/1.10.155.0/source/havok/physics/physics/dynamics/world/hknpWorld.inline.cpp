// The inline functions and templates of headers that the original's compiler wrote out for hknpWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/common/base/container/commandstream/hkcommandstream.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/monitor/hkmonitorstream.h"
#include "havok/common/base/thread/task/hktask.h"
#include "havok/common/base/thread/task/hktaskgraph.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h"
#include "havok/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"
#include "havok/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/physics/physics/dynamics/world/hknpworld.local.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/physics/physics/dynamics/world/shapemanager/hknpshapemanager.h"
#include "havok/physics/physics/extensions/actions/hknpactionmanager.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkBlockStreamBase::LinkedRange::appendPersistentRange<hkBlockStreamBase::LinkedRange>(hkBlockStreamBase::LinkedRange *);
template void hkArrayUtil::construct<hkTaskGraph::TaskInfo>(hkTaskGraph::TaskInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkMassElement>(hkMassElement *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpDeactivationState>(hknpDeactivationState *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkBlockStreamBase::LinkedRange>(hkBlockStreamBase::LinkedRange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> *, int, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkBlockStreamBase::Block *>(hkBlockStreamBase::Block **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkTaskGraph::Dependency>(hkTaskGraph::Dependency *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkTaskGraph::TaskInfo>(hkTaskGraph::TaskInfo *, int, hkTrait::TraitBool<0>);
