// The inline functions and templates of headers that the original's compiler wrote out for hknpPrepare2ndRoundNarrowPhaseTask.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpPrepare2ndRoundNarrowPhaseTask;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpprepare2ndroundnarrowphasetask.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/source/physics/physics/hknptypes.h"

template hkResult hkArrayBase<hknpCollisionCacheRange>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::reserve(int);
