// The inline functions and templates of headers that the original's compiler wrote out for hkJobQueue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/queue/hkqueue.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/common/base/thread/semaphore/hksemaphore.h"
#include "havok/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::construct<hkJobQueue::CustomJobTypeSetup>(hkJobQueue::CustomJobTypeSetup *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkJobQueue::CustomJobTypeSetup>(hkJobQueue::CustomJobTypeSetup *, int, hkTrait::TraitBool<0>);
template hkJobQueue::JobQueueEntry * hkAllocateChunk<hkJobQueue::JobQueueEntry>(int, int);
template void hkDeallocateChunk<hkJobQueue::JobQueueEntry>(hkJobQueue::JobQueueEntry *, int, int);
template hkArray<int, hkContainerHeapAllocator>::hkArray(hkArray<int, hkContainerHeapAllocator> const &);
template hkArray<hkJobQueue::CustomJobTypeSetup, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkJobQueue::CustomJobTypeSetup>::hkArrayBase();
template hkEnum<hkJobSpuType, unsigned char>::hkEnum();
template hkEnum<hkJobType, unsigned char>::hkEnum();
