// The inline functions and templates of headers that the original's compiler wrote out for hkVdbStreamReportUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkTrackerScanSnapshot;
class __declspec(dllexport) hkMemorySnapshot;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/system/util/hkmemorysnapshot.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackerscansnapshot.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/memory/system/util/hkmemorysnapshot.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template int hkPointerMap<hkTrackerScanSnapshot::Block const *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template int hkPointerMap<hkTrackerTypeTreeNode const *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkTrackerScanSnapshot::Block const *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkTrackerTypeTreeNode const *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkTrackerScanSnapshot::Block const *, int, hkContainerHeapAllocator>::StoreCast<hkTrackerScanSnapshot::Block const *>(hkTrackerScanSnapshot::Block const *);
template unsigned __int64 hkPointerMap<hkTrackerTypeTreeNode const *, int, hkContainerHeapAllocator>::StoreCast<hkTrackerTypeTreeNode const *>(hkTrackerTypeTreeNode const *);
template hkPointerMap<hkTrackerScanSnapshot::Block const *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hkTrackerTypeTreeNode const *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hkTrackerScanSnapshot::Block const *, int, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hkTrackerTypeTreeNode const *, int, hkContainerHeapAllocator>::~hkPointerMap();
template hkTrackerScanSnapshot::Block *const & hkArrayBase<hkTrackerScanSnapshot::Block *>::operator[](int) const;
template hkMemorySnapshot::Allocation const & hkArrayBase<hkMemorySnapshot::Allocation>::operator[](int) const;
template unsigned __int64 hkPointerMapCast<hkTrackerScanSnapshot::Block const *, unsigned __int64>::StoreCast(hkTrackerScanSnapshot::Block const *);
template unsigned __int64 hkPointerMapCast<hkTrackerTypeTreeNode const *, unsigned __int64>::StoreCast(hkTrackerTypeTreeNode const *);
template hkTrackerScanSnapshot::Block *const * hkArrayBase<hkTrackerScanSnapshot::Block *>::begin() const;
template hkResult hkPointerMap<hkTrackerTypeTreeNode const *, int, hkContainerHeapAllocator>::get(hkTrackerTypeTreeNode const *, int *) const;
template struct Emit<const hkArray<hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> & (hkTrackerScanSnapshot::*)() const, &hkTrackerScanSnapshot::getBlocks>;
template int hkArrayBase<hkTrackerScanSnapshot::Block *>::getSize() const;
template int hkPointerMap<hkTrackerTypeTreeNode const *, int, hkContainerHeapAllocator>::getSize() const;
template int hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::getSize() const;
template int hkPointerMap<hkTrackerScanSnapshot::Block const *, int, hkContainerHeapAllocator>::getWithDefault(hkTrackerScanSnapshot::Block const *, int) const;
template unsigned int hkPointerMap<hkTrackerScanSnapshot::Block const *, int, hkContainerHeapAllocator>::insert(hkTrackerScanSnapshot::Block const *, int);
template unsigned int hkPointerMap<hkTrackerTypeTreeNode const *, int, hkContainerHeapAllocator>::insert(hkTrackerTypeTreeNode const *, int);
