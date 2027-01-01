// The inline functions and templates of headers that the original's compiler wrote out for hknpPrepare2ndRoundNarrowPhaseTask.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpnarrowphasetask.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/hknptypes.h"

template hkResult hkArrayBase<hknpNarrowPhaseTask::NewPairSubTask>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpCollisionCacheRange>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArray<hknpNarrowPhaseTask::NewPairSubTask, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::reserve(int);
