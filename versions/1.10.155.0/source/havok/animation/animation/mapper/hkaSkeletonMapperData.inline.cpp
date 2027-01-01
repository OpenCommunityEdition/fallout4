// The inline functions and templates of headers that the original's compiler wrote out for hkaSkeletonMapperData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapperdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hkaSkeletonMapperData::ChainMapping>(hkaSkeletonMapperData::ChainMapping *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkaSkeletonMapperData::PartitionMappingRange>(hkaSkeletonMapperData::PartitionMappingRange *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkaSkeletonMapperData::SimpleMapping>(hkaSkeletonMapperData::SimpleMapping *, int, hkTrait::TraitBool<1>);
template hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>::hkArray();
template hkArray<hkaSkeletonMapperData::PartitionMappingRange, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkaSkeletonMapperData::PartitionMappingRange, hkContainerHeapAllocator>::hkArray();
template hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkaSkeletonMapperData::ChainMapping>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkaSkeletonMapperData::ChainMapping>::hkArrayBase();
template hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::hkArrayBase();
template hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::hkArrayBase();
template hkEnum<hkaSkeletonMapperData::MappingType, int>::hkEnum();
template hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkaSkeletonMapperData::PartitionMappingRange, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkaSkeletonMapperData::ChainMapping>::~hkArrayBase();
template hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::~hkArrayBase();
template hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::~hkArrayBase();
template void hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaSkeletonMapperData::ChainMapping>::clear();
template void hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::clear();
template void hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::clear();
template void hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkaSkeletonMapperData::PartitionMappingRange, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator>::clearAndDeallocate();
