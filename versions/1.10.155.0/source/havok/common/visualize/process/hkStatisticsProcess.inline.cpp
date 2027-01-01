// The inline functions and templates of headers that the original's compiler wrote out for hkStatisticsProcess.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkStatisticsProcess;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/process/hkstatisticsprocess.h"
#include "havok/common/visualize/serialize/hkobjectserialize.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template char const ** hkMemoryAllocator::_bufAlloc<char const *>(int &);
template void hkMemoryAllocator::_bufFree<char const *>(void *, int);
template void hkArrayUtil::construct<hkMonitorStreamStringMap::StringMap>(hkMonitorStreamStringMap::StringMap *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkObjectSerialize::GlobalFixup>(hkObjectSerialize::GlobalFixup *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMonitorStreamStringMap::StringMap>(hkMonitorStreamStringMap::StringMap *, int, hkTrait::TraitBool<0>);
template hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator>::hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator>();
template hkArrayBase<hkObjectSerialize::GlobalFixup>::hkArrayBase<hkObjectSerialize::GlobalFixup>();
template hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator>::~hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator>();
template hkArray<hkMonitorStreamStringMap::StringMap, hkContainerHeapAllocator>::~hkArray<hkMonitorStreamStringMap::StringMap, hkContainerHeapAllocator>();
template hkArrayBase<hkObjectSerialize::GlobalFixup>::~hkArrayBase<hkObjectSerialize::GlobalFixup>();
template hkArrayBase<hkMonitorStreamStringMap::StringMap>::~hkArrayBase<hkMonitorStreamStringMap::StringMap>();
template hkArray<char const *, hkContainerHeapAllocator> & hkArray<char const *, hkContainerHeapAllocator>::operator=(hkArray<char const *, hkContainerHeapAllocator> const &);
template void hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter, unsigned int>::operator=(hkMonitorStreamFrameInfo::AbsoluteTimeCounter);
template void hkArrayBase<hkObjectSerialize::GlobalFixup>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMonitorStreamStringMap::StringMap>::_clearAndDeallocate(hkMemoryAllocator &);
template hkMonitorStreamStringMap::StringMap & hkArrayBase<hkMonitorStreamStringMap::StringMap>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkObjectSerialize::GlobalFixup>::clear();
template void hkArrayBase<hkMonitorStreamStringMap::StringMap>::clear();
template void hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkMonitorStreamStringMap::StringMap, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<char const *>::copy(char const **, char const *const *, int);
template hkArrayBase<char const *> & hkArrayBase<char const *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<char const *> const &, hkTrait::TraitBool<1>);
template hkMonitorStreamStringMap::StringMap & hkArray<hkMonitorStreamStringMap::StringMap, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkObjectSerialize::GlobalFixup>::getCapacity() const;
template int hkArrayBase<hkMonitorStreamStringMap::StringMap>::getCapacity() const;
