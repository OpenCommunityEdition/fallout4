// The inline functions and templates of headers that the original's compiler wrote out for hkTrackerSnapshot.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkArrayStreamWriter;
class __declspec(dllexport) hkMemoryTracker;

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/system/util/hkmemorysnapshot.h"
#include "havok/common/base/memory/tracker/default/hkdefaultmemorytracker.h"
#include "havok/common/base/memory/tracker/hkmemorytracker.h"
#include "havok/common/base/system/io/writer/array/hkarraystreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/memory/system/util/hkmemorysnapshot.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkDefaultMemoryTracker::ClassAlloc * hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::LoadCast<hkDefaultMemoryTracker::ClassAlloc *>(unsigned __int64);
template void hkArrayUtil::construct<hkDefaultMemoryTracker::ClassAlloc>(hkDefaultMemoryTracker::ClassAlloc *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkDefaultMemoryTracker::ClassAlloc>(hkDefaultMemoryTracker::ClassAlloc *, int, hkDefaultMemoryTracker::ClassAlloc const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDefaultMemoryTracker::ClassAlloc>(hkDefaultMemoryTracker::ClassAlloc *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::quickSort<hkDefaultMemoryTracker::ClassAlloc, unsigned int (*)(hkDefaultMemoryTracker::ClassAlloc const &, hkDefaultMemoryTracker::ClassAlloc const &)>(hkDefaultMemoryTracker::ClassAlloc *, int, unsigned int (*)(hkDefaultMemoryTracker::ClassAlloc const &, hkDefaultMemoryTracker::ClassAlloc const &));
template void hkAlgorithm::quickSortRecursive<hkDefaultMemoryTracker::ClassAlloc, unsigned int (*)(hkDefaultMemoryTracker::ClassAlloc const &, hkDefaultMemoryTracker::ClassAlloc const &)>(hkDefaultMemoryTracker::ClassAlloc *, int, int, unsigned int (*)(hkDefaultMemoryTracker::ClassAlloc const &, hkDefaultMemoryTracker::ClassAlloc const &));
template void hkAlgorithm::swap<hkMemoryAllocator *>(hkMemoryAllocator *&, hkMemoryAllocator *&);
template hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::hkArrayBase();
template hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::~hkArrayBase();
template hkDefaultMemoryTracker::ClassAlloc const & hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::operator[](int) const;
template hkDefaultMemoryTracker::ClassAlloc * hkPointerMapCast<hkDefaultMemoryTracker::ClassAlloc *, unsigned __int64>::LoadCast(unsigned __int64);
template void hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_append(hkMemoryAllocator &, hkDefaultMemoryTracker::ClassAlloc const *, int);
template void hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_clearAndDeallocate(hkMemoryAllocator &);
template hkDefaultMemoryTracker::ClassAlloc & hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_setDataUnchecked(hkDefaultMemoryTracker::ClassAlloc *, int, int);
template void hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_setSize(hkMemoryAllocator &, int);
template hkDefaultMemoryTracker::ClassAlloc * hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::begin();
template hkDefaultMemoryTracker::ClassAlloc const * hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::begin() const;
template void hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::clear();
template struct Emit<const hkArrayBase<hkMemorySnapshot::Allocation> & (hkMemorySnapshot::*)() const, &hkMemorySnapshot::getAllocations>;
template int hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::getCapacity() const;
template int hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::getCapacityAndFlags() const;
template Dummy * hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::getIterator() const;
template Dummy * hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::getNext(Dummy *) const;
template int hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::getSize() const;
template int hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::getSize() const;
template hkDefaultMemoryTracker::ClassAlloc * hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::getValue(Dummy *) const;
template hkBool hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::isValid(Dummy *) const;
