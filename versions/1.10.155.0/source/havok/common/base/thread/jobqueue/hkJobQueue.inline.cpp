// The inline functions and templates of headers that the original's compiler wrote out for hkJobQueue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::construct<hkJobQueue::CustomJobTypeSetup>(hkJobQueue::CustomJobTypeSetup *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkJobQueue::CustomJobTypeSetup>(hkJobQueue::CustomJobTypeSetup *, int, hkTrait::TraitBool<0>);
template hkJobQueue::JobQueueEntry * hkAllocateChunk<hkJobQueue::JobQueueEntry>(int, int);
template void hkDeallocateChunk<hkJobQueue::JobQueueEntry>(hkJobQueue::JobQueueEntry *, int, int);
template hkArray<hkJobQueue::CustomJobTypeSetup, hkContainerHeapAllocator>::hkArray<hkJobQueue::CustomJobTypeSetup, hkContainerHeapAllocator>();
template hkArrayBase<hkJobQueue::CustomJobTypeSetup>::hkArrayBase<hkJobQueue::CustomJobTypeSetup>();
template hkEnum<hkJobSpuType, unsigned char>::hkEnum<hkJobSpuType, unsigned char>();
template hkEnum<hkJobType, unsigned char>::hkEnum<hkJobType, unsigned char>();
