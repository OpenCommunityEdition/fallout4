// The inline functions and templates of headers that the original's compiler wrote out for hkTrackerScanSnapshot.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkTrackerScanSnapshot;
class __declspec(dllexport) hkTrackerSnapshot;

#include <new>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackerscansnapshot.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackersnapshot.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkTrackerScanSnapshot::Block * hkPointerMap<void const *, hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator>::LoadCast<hkTrackerScanSnapshot::Block *>(unsigned __int64);
template unsigned __int64 hkPointerMap<void const *, hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator>::StoreCast<hkTrackerScanSnapshot::Block *>(hkTrackerScanSnapshot::Block *);
template unsigned __int64 hkPointerMap<void const *, hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator>::StoreCast<void const *>(void const *);
template void hkArrayUtil::construct<hkTrackerScanSnapshot::Block const *>(hkTrackerScanSnapshot::Block const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkTrackerScanSnapshot::Block *>(hkTrackerScanSnapshot::Block **, int, hkTrackerScanSnapshot::Block *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkTrackerScanSnapshot::Block *>(hkTrackerScanSnapshot::Block **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkTrackerScanSnapshot::Block const *>(hkTrackerScanSnapshot::Block const **, int, hkTrait::TraitBool<1>);
template void hkAlgorithm::quickSort<hkTrackerScanSnapshot::Block *, hkBool (*)(hkTrackerScanSnapshot::Block const *, hkTrackerScanSnapshot::Block const *)>(hkTrackerScanSnapshot::Block **, int, hkBool (*)(hkTrackerScanSnapshot::Block const *, hkTrackerScanSnapshot::Block const *));
template void hkAlgorithm::quickSort<hkTrackerScanSnapshot::Block const *, hkBool (*)(hkTrackerScanSnapshot::Block const *, hkTrackerScanSnapshot::Block const *)>(hkTrackerScanSnapshot::Block const **, int, hkBool (*)(hkTrackerScanSnapshot::Block const *, hkTrackerScanSnapshot::Block const *));
template void hkAlgorithm::quickSortRecursive<hkTrackerScanSnapshot::Block *, hkBool (*)(hkTrackerScanSnapshot::Block const *, hkTrackerScanSnapshot::Block const *)>(hkTrackerScanSnapshot::Block **, int, int, hkBool (*)(hkTrackerScanSnapshot::Block const *, hkTrackerScanSnapshot::Block const *));
template void hkAlgorithm::quickSortRecursive<hkTrackerScanSnapshot::Block const *, hkBool (*)(hkTrackerScanSnapshot::Block const *, hkTrackerScanSnapshot::Block const *)>(hkTrackerScanSnapshot::Block const **, int, int, hkBool (*)(hkTrackerScanSnapshot::Block const *, hkTrackerScanSnapshot::Block const *));
template hkArray<hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkTrackerScanSnapshot::Block const *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkTrackerScanSnapshot::Block *>::hkArrayBase();
template hkArrayBase<hkTrackerScanSnapshot::Block const *>::hkArrayBase();
template hkPointerMap<void const *, hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator>::hkPointerMap();
template hkRefPtr<hkTrackerLayoutCalculator>::hkRefPtr(hkTrackerLayoutCalculator *);
template hkRefPtr<hkTrackerLayoutCalculator>::hkRefPtr();
template hkArray<hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkTrackerScanSnapshot::Block const *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkTrackerScanSnapshot::Block *>::~hkArrayBase();
template hkArrayBase<hkTrackerScanSnapshot::Block const *>::~hkArrayBase();
template hkPointerMap<void const *, hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator>::~hkPointerMap();
template hkRefPtr<hkTrackerLayoutCalculator>::~hkRefPtr();
template hkTrackerScanSnapshot::Block * hkPointerMapCast<hkTrackerScanSnapshot::Block *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkTrackerScanSnapshot::Block *, unsigned __int64>::StoreCast(hkTrackerScanSnapshot::Block *);
template void hkArrayBase<hkTrackerScanSnapshot::Block *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTrackerScanSnapshot::Block const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTrackerScanSnapshot::Block *>::_pushBack(hkMemoryAllocator &, hkTrackerScanSnapshot::Block *const &);
template hkResult hkArrayBase<hkTrackerScanSnapshot::Block const *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkTrackerScanSnapshot::Block const *>::_setSize(hkMemoryAllocator &, int);
template hkTrackerScanSnapshot::Block ** hkArrayBase<hkTrackerScanSnapshot::Block *>::begin();
template hkTrackerScanSnapshot::Block const ** hkArrayBase<hkTrackerScanSnapshot::Block const *>::begin();
template void hkArrayBase<hkTrackerScanSnapshot::Block *>::clear();
template void hkArrayBase<hkTrackerScanSnapshot::Block const *>::clear();
template void hkPointerMap<void const *, hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator>::clear();
template void hkArray<hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkTrackerScanSnapshot::Block const *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkTrackerScanSnapshot::Block *>::getCapacity() const;
template int hkArrayBase<hkTrackerScanSnapshot::Block const *>::getCapacity() const;
template int hkArrayBase<hkTrackerScanSnapshot::Block const *>::getSize() const;
template hkTrackerScanSnapshot::Block * hkPointerMap<void const *, hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator>::getWithDefault(void const *, hkTrackerScanSnapshot::Block *) const;
template unsigned int hkPointerMap<void const *, hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator>::insert(void const *, hkTrackerScanSnapshot::Block *);
template hkBool hkArrayBase<char>::isEmpty() const;
template void hkArray<hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator>::pushBack(hkTrackerScanSnapshot::Block *const &);
template void hkArray<hkTrackerScanSnapshot::Block const *, hkContainerHeapAllocator>::setSize(int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const hkTrackerTypeTreeNode * a0, const void * a1, unsigned __int64 a2) { ::new (p) hkTrackerScanSnapshot::Block(a0, a1, a2); }
#pragma inline_depth()
