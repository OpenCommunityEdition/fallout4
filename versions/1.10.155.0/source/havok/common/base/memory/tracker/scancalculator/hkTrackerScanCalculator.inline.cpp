// The inline functions and templates of headers that the original's compiler wrote out for hkTrackerScanCalculator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkTrackerLayoutBlock;
class __declspec(dllexport) hkTrackerScanSnapshot;
class __declspec(dllexport) hkTrackerLayoutCalculator;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/tracker/default/hkdefaultmemorytracker.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackerscansnapshot.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackersnapshot.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreecache.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArrayUtil::constructWithCopy<hkTrackerLayoutBlock const *>(hkTrackerLayoutBlock const **, int, hkTrackerLayoutBlock const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<void const *>(void const **, int, hkTrait::TraitBool<1>);
template hkArray<void const *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<void const *>::hkArrayBase();
template hkArray<void const *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<void const *>::~hkArrayBase();
template hkTrackerLayoutBlock const *& hkArrayBase<hkTrackerLayoutBlock const *>::operator[](int);
template void const *const & hkArrayBase<void const *>::operator[](int) const;
template void hkArrayBase<void const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTrackerLayoutBlock const *>::_pushBack(hkMemoryAllocator &, hkTrackerLayoutBlock const *const &);
template void hkArrayBase<void const *>::clear();
template void hkArray<void const *, hkContainerHeapAllocator>::clearAndDeallocate();
template struct Emit<const hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> & (hkTrackerSnapshot::*)() const, &hkTrackerSnapshot::getClassAllocs>;
template struct Emit<hkArray<hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> & (hkTrackerScanSnapshot::*)(), &hkTrackerScanSnapshot::getReferences>;
template int hkArrayBase<void const *>::getSize() const;
template void hkArray<hkTrackerLayoutBlock const *, hkContainerTempAllocator>::pushBack(hkTrackerLayoutBlock const *const &);
