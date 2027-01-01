// The inline functions and templates of headers that the original's compiler wrote out for hknpPrepare2ndRoundNarrowPhaseTask.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpPrepare2ndRoundNarrowPhaseTask;
class __declspec(dllexport) hknpDeactivationManager;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpnarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpprepare2ndroundnarrowphasetask.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/hknptypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArrayUtil::construct<hknpNarrowPhaseTask::NewPairSubTask>(hknpNarrowPhaseTask::NewPairSubTask *, int, hkTrait::TraitBool<0>);
template hkResult hkArrayBase<hknpNarrowPhaseTask::NewPairSubTask>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpCollisionCacheRange>::_reserve(hkMemoryAllocator &, int);
template hknpNarrowPhaseTask::NewPairSubTask * hkArrayBase<hknpNarrowPhaseTask::NewPairSubTask>::expandByUnchecked(int);
template hkResult hkArray<hknpNarrowPhaseTask::NewPairSubTask, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::reserve(int);
template struct Emit<int (hknpConstraintAtomSolverSetup::ConstraintStates::*)() const, &hknpConstraintAtomSolverSetup::ConstraintStates::getFirstReactivatedIndex>;
template struct Emit<int (hknpConstraintAtomSolverSetup::ConstraintStates::*)() const, &hknpConstraintAtomSolverSetup::ConstraintStates::getLastReactivatedIndex>;
