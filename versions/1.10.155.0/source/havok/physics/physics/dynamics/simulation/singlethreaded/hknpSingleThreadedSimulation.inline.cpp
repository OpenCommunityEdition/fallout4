// The inline functions and templates of headers that the original's compiler wrote out for hknpSingleThreadedSimulation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCollideTimers;
class __declspec(dllexport) hknpSingleThreadedSolverData;
class __declspec(dllexport) hknpConstraintManager;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/narrowphase/hknpcollidetimers.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#ifdef BETAVERSION
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkFlags<hknpCsJacGridSchedulerInfo::FlagBits, int>::hkFlags();
template hknpCsAtomJacRange & hkArrayBase<hknpCsAtomJacRange>::operator[](int);
template hkAabb16 const * hkArrayBase<hkAabb16>::begin() const;
template struct Emit<const hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> & (hknpDeactivationManager::*)() const, &hknpDeactivationManager::getBodyLinks>;
template struct Emit<const hkArray<hkAabb16, hkContainerHeapAllocator> & (hknpBodyManager::*)() const, &hknpBodyManager::getPreviousAabbs>;
template int hkArrayBase<hknpSolverVelocity>::getSize() const;
template hkBool hkArrayBase<hknpDeactivatedIsland *>::isEmpty() const;

#ifdef BETAVERSION
template hkBlockStreamBase::Block *const & hkArrayBase<hkBlockStreamBase::Block *>::operator[](int) const;
#endif
