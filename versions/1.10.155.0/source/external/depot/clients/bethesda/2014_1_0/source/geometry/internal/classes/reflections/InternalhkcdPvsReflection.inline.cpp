// The inline functions and templates of headers that the original's compiler wrote out for InternalhkcdPvsReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/pvs/hkcdpvs.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkcdStaticPvs::BlockHeader>(hkcdStaticPvs::BlockHeader *, int, hkTrait::TraitBool<0>);
template hkArray<hkcdStaticPvs::BlockHeader, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdStaticPvs::BlockHeader>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkcdStaticPvs::BlockHeader, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkcdStaticPvs::BlockHeader>::~hkArrayBase();
template void hkArrayBase<hkcdStaticPvs::BlockHeader>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdStaticPvs::BlockHeader>::clear();
template void hkArray<hkcdStaticPvs::BlockHeader, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkcdStaticPvs::BlockHeader>::getCapacity() const;
