// The inline functions and templates of headers that the original's compiler wrote out for hkTrackerLayoutCalculator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkTrackerArrayLayoutHandler;
class __declspec(dllexport) hkTrackerEnumLayoutHandler;
class __declspec(dllexport) hkTrackerFlagsLayoutHandler;
class __declspec(dllexport) hkTrackerJobQueueDynamicDataLayoutHandler;
class __declspec(dllexport) hkTrackerJobQueueLayoutHandler;
class __declspec(dllexport) hkTrackerPadSpuLayoutHandler;
class __declspec(dllexport) hkTrackerPointerMapLayoutHandler;
class __declspec(dllexport) hkTrackerQueueLayoutHandler;
class __declspec(dllexport) hkTrackerRefPtrLayoutHandler;
class __declspec(dllexport) hkTrackerSetLayoutHandler;
class __declspec(dllexport) hkTrackerStringMapLayoutHandler;
class __declspec(dllexport) hkTrackerStringPtrLayoutHandler;
class __declspec(dllexport) hkTrackerTypeLayout;
class __declspec(dllexport) hkTrackerLayoutCalculator;
class __declspec(dllexport) hkTrackerLayoutHandler;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/tracker/hkmemorytracker.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerarraylayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerenumlayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerflagslayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerjobqueuelayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerpadspulayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerpointermaplayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerqueuelayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerrefptrlayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackersetlayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerstringmaplayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerstringptrlayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreecache.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkTrackerTypeLayout const * hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::LoadCast<hkTrackerTypeLayout const *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkTrackerTypeTreeNode const *, unsigned __int64, hkContainerHeapAllocator>::LoadCast<unsigned __int64>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::StoreCast<hkTrackerTypeLayout const *>(hkTrackerTypeLayout const *);
template unsigned __int64 hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::StoreCast<hkTrackerTypeTreeNode const *>(hkTrackerTypeTreeNode const *);
template unsigned __int64 hkPointerMap<hkTrackerTypeTreeNode const *, unsigned __int64, hkContainerHeapAllocator>::StoreCast<hkTrackerTypeTreeNode const *>(hkTrackerTypeTreeNode const *);
template unsigned __int64 hkPointerMap<hkTrackerTypeTreeNode const *, unsigned __int64, hkContainerHeapAllocator>::StoreCast<unsigned __int64>(unsigned __int64);
template void hkArray<hkTrackerLayoutBlock const *, hkContainerTempAllocator>::append<hkTrackerLayoutBlock const *>(hkArrayBase<hkTrackerLayoutBlock const *> const &);
template void hkArrayUtil::construct<hkMemoryTracker::TypeDefinition const *>(hkMemoryTracker::TypeDefinition const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkTrackerTypeLayout::Member>(hkTrackerTypeLayout::Member *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkTrackerLayoutBlock const *>(hkTrackerLayoutBlock const **, int, hkTrackerLayoutBlock const *const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<void const *>(void const **, int, void const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkMemoryTracker::TypeDefinition const *>(hkMemoryTracker::TypeDefinition const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkTrackerLayoutBlock const *>(hkTrackerLayoutBlock const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkTrackerTypeLayout::Member>(hkTrackerTypeLayout::Member *, int, hkTrait::TraitBool<0>);
template hkArray<hkMemoryTracker::TypeDefinition const *, hkContainerHeapAllocator>::hkArray<hkMemoryTracker::TypeDefinition const *, hkContainerHeapAllocator>();
template hkArray<hkTrackerLayoutBlock const *, hkContainerTempAllocator>::hkArray<hkTrackerLayoutBlock const *, hkContainerTempAllocator>();
template hkArray<hkTrackerTypeLayout::Member, hkContainerHeapAllocator>::hkArray<hkTrackerTypeLayout::Member, hkContainerHeapAllocator>();
template hkArrayBase<hkMemoryTracker::TypeDefinition const *>::hkArrayBase<hkMemoryTracker::TypeDefinition const *>();
template hkArrayBase<hkTrackerLayoutBlock const *>::hkArrayBase<hkTrackerLayoutBlock const *>();
template hkArrayBase<hkTrackerTypeLayout::Member>::hkArrayBase<hkTrackerTypeLayout::Member>();
template hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>();
template hkPointerMap<hkTrackerTypeTreeNode const *, unsigned __int64, hkContainerHeapAllocator>::hkPointerMap<hkTrackerTypeTreeNode const *, unsigned __int64, hkContainerHeapAllocator>();
template hkRefPtr<hkTrackerTypeTreeCache>::hkRefPtr(hkTrackerTypeTreeCache *);
template hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>();
template hkArray<hkMemoryTracker::TypeDefinition const *, hkContainerHeapAllocator>::~hkArray<hkMemoryTracker::TypeDefinition const *, hkContainerHeapAllocator>();
template hkArray<hkTrackerLayoutBlock const *, hkContainerTempAllocator>::~hkArray<hkTrackerLayoutBlock const *, hkContainerTempAllocator>();
template hkArray<hkTrackerTypeLayout::Member, hkContainerHeapAllocator>::~hkArray<hkTrackerTypeLayout::Member, hkContainerHeapAllocator>();
template hkArrayBase<hkMemoryTracker::TypeDefinition const *>::~hkArrayBase<hkMemoryTracker::TypeDefinition const *>();
template hkArrayBase<hkTrackerLayoutBlock const *>::~hkArrayBase<hkTrackerLayoutBlock const *>();
template hkArrayBase<hkTrackerTypeLayout::Member>::~hkArrayBase<hkTrackerTypeLayout::Member>();
template hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::~hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>();
template hkPointerMap<hkTrackerTypeTreeNode const *, unsigned __int64, hkContainerHeapAllocator>::~hkPointerMap<hkTrackerTypeTreeNode const *, unsigned __int64, hkContainerHeapAllocator>();
template hkRefPtr<hkTrackerTypeTreeCache>::~hkRefPtr<hkTrackerTypeTreeCache>();
template hkStorageStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::~hkStorageStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>();
template hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::~hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>();
template hkMemoryTracker::TypeDefinition const *& hkArrayBase<hkMemoryTracker::TypeDefinition const *>::operator[](int);
template hkTrackerTypeLayout::Member & hkArrayBase<hkTrackerTypeLayout::Member>::operator[](int);
template hkTrackerTypeLayout::Member const & hkArrayBase<hkTrackerTypeLayout::Member>::operator[](int) const;
template hkTrackerTypeLayout const * hkPointerMapCast<hkTrackerTypeLayout const *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkTrackerTypeLayout const *, unsigned __int64>::StoreCast(hkTrackerTypeLayout const *);
template void hkArrayBase<hkTrackerLayoutBlock const *>::_append(hkMemoryAllocator &, hkTrackerLayoutBlock const *const *, int);
template void hkArrayBase<hkMemoryTracker::TypeDefinition const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTrackerLayoutBlock const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTrackerTypeLayout::Member>::_clearAndDeallocate(hkMemoryAllocator &);
template hkTrackerTypeLayout::Member & hkArrayBase<hkTrackerTypeLayout::Member>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<void const *>::_pushBack(hkMemoryAllocator &, void const *const &);
template hkResult hkArrayBase<hkMemoryTracker::TypeDefinition const *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkTrackerLayoutBlock const *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkMemoryTracker::TypeDefinition const *>::_setSize(hkMemoryAllocator &, int);
template void hkArray<hkTrackerLayoutBlock const *, hkContainerTempAllocator>::append(hkTrackerLayoutBlock const *const *, int);
template hkMemoryTracker::TypeDefinition const ** hkArrayBase<hkMemoryTracker::TypeDefinition const *>::begin();
template hkTrackerLayoutBlock const *const * hkArrayBase<hkTrackerLayoutBlock const *>::begin() const;
template void hkArrayBase<hkMemoryTracker::TypeDefinition const *>::clear();
template void hkArrayBase<hkTrackerLayoutBlock const *>::clear();
template void hkArrayBase<hkTrackerTypeLayout::Member>::clear();
template void hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::clear();
template void hkStorageStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::clear();
template void hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::clear();
template void hkArray<hkMemoryTracker::TypeDefinition const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkTrackerLayoutBlock const *, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkTrackerTypeLayout::Member, hkContainerHeapAllocator>::clearAndDeallocate();
template hkTrackerTypeLayout::Member & hkArray<hkTrackerTypeLayout::Member, hkContainerHeapAllocator>::expandOne();
template Dummy * hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::findKey(hkTrackerTypeTreeNode const *) const;
template Dummy * hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::findKey(char const *) const;
template int hkArrayBase<hkMemoryTracker::TypeDefinition const *>::getCapacity() const;
template int hkArrayBase<hkTrackerLayoutBlock const *>::getCapacity() const;
template int hkArrayBase<void const *>::getCapacity() const;
template int hkArrayBase<hkTrackerTypeLayout::Member>::getCapacity() const;
template Dummy * hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::getIterator() const;
template char const * hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkArrayBase<hkMemoryTracker::TypeDefinition const *>::getSize() const;
template int hkArrayBase<hkTrackerLayoutBlock const *>::getSize() const;
template int hkArrayBase<hkTrackerTypeLayout::Member>::getSize() const;
template hkTrackerTypeLayout const * hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkTrackerLayoutHandler * hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkTrackerTypeLayout const * hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::getWithDefault(hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *) const;
template unsigned __int64 hkPointerMap<hkTrackerTypeTreeNode const *, unsigned __int64, hkContainerHeapAllocator>::getWithDefault(hkTrackerTypeTreeNode const *, unsigned __int64) const;
template hkTrackerLayoutHandler * hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::getWithDefault(char const *, hkTrackerLayoutHandler *) const;
template hkBool hkPointerMap<hkTrackerTypeTreeNode const *, int, hkContainerHeapAllocator>::hasKey(hkTrackerTypeTreeNode const *) const;
template unsigned int hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::insert(hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *);
template unsigned int hkPointerMap<hkTrackerTypeTreeNode const *, unsigned __int64, hkContainerHeapAllocator>::insert(hkTrackerTypeTreeNode const *, unsigned __int64);
template char const * hkStorageStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::insert(char const *, hkTrackerLayoutHandler *);
template void hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::insert(char const *, hkTrackerLayoutHandler *);
template hkBool hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkArray<void const *, hkContainerHeapAllocator>::pushBack(void const *const &);
template void hkArray<hkMemoryTracker::TypeDefinition const *, hkContainerHeapAllocator>::setSize(int);
template void hkPointerMap<hkTrackerTypeTreeNode const *, hkTrackerTypeLayout const *, hkContainerHeapAllocator>::setValue(Dummy *, hkTrackerTypeLayout const *);
template void hkStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator>::setValue(Dummy *, hkTrackerLayoutHandler *);
template hkTrackerTypeTreeCache * hkRefPtr<hkTrackerTypeTreeCache>::val() const;
