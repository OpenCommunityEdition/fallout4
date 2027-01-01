// The inline functions and templates of headers that the original's compiler wrote out for hkDeepCopier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/serialize/hkrelocationinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

template unsigned __int64 hkPointerMap<void const *, void *, hkContainerHeapAllocator>::StoreCast<void *>(void *);
template unsigned __int64 hkPointerMap<void const *, void *, hkContainerHeapAllocator>::StoreCast<void const *>(void const *);
template hkPointerMap<void *, int, hkContainerHeapAllocator>::hkPointerMap<void *, int, hkContainerHeapAllocator>();
template hkPointerMap<void *, int, hkContainerHeapAllocator>::~hkPointerMap<void *, int, hkContainerHeapAllocator>();
template void * hkPointerMap<void const *, void *, hkContainerHeapAllocator>::getWithDefault(void const *, void *) const;
template unsigned int hkPointerMap<void const *, void *, hkContainerHeapAllocator>::insert(void const *, void *);

#ifdef BETAVERSION
template int hkPointerMap<void *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template unsigned __int64 hkPointerMap<void *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<void *, int, hkContainerHeapAllocator>::StoreCast<void *>(void *);
template void hkArrayUtil::destruct<hkRelocationInfo::Finish>(hkRelocationInfo::Finish *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRelocationInfo::Global>(hkRelocationInfo::Global *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRelocationInfo::Import>(hkRelocationInfo::Import *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRelocationInfo::Local>(hkRelocationInfo::Local *, int, hkTrait::TraitBool<1>);
template hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator>::hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator>();
template hkArrayBase<hkRelocationInfo::Finish>::hkArrayBase<hkRelocationInfo::Finish>();
template hkArrayBase<hkRelocationInfo::Global>::hkArrayBase<hkRelocationInfo::Global>();
template hkArrayBase<hkRelocationInfo::Import>::hkArrayBase<hkRelocationInfo::Import>();
template hkArrayBase<hkRelocationInfo::Local>::hkArrayBase<hkRelocationInfo::Local>();
template hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::~hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::~hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::~hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator>::~hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator>();
template hkArrayBase<hkRelocationInfo::Finish>::~hkArrayBase<hkRelocationInfo::Finish>();
template hkArrayBase<hkRelocationInfo::Global>::~hkArrayBase<hkRelocationInfo::Global>();
template hkArrayBase<hkRelocationInfo::Import>::~hkArrayBase<hkRelocationInfo::Import>();
template hkArrayBase<hkRelocationInfo::Local>::~hkArrayBase<hkRelocationInfo::Local>();
template hkRelocationInfo::Global & hkArrayBase<hkRelocationInfo::Global>::operator[](int);
template hkRelocationInfo::Local & hkArrayBase<hkRelocationInfo::Local>::operator[](int);
template unsigned __int64 hkPointerMapCast<void *, unsigned __int64>::StoreCast(void *);
template void hkArrayBase<hkRelocationInfo::Finish>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRelocationInfo::Global>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRelocationInfo::Import>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRelocationInfo::Local>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRelocationInfo::Finish>::clear();
template void hkArrayBase<hkRelocationInfo::Global>::clear();
template void hkArrayBase<hkRelocationInfo::Import>::clear();
template void hkArrayBase<hkRelocationInfo::Local>::clear();
template void hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRelocationInfo::Finish>::getCapacity() const;
template int hkArrayBase<hkRelocationInfo::Global>::getCapacity() const;
template int hkArrayBase<hkRelocationInfo::Import>::getCapacity() const;
template int hkArrayBase<hkRelocationInfo::Local>::getCapacity() const;
template int hkArrayBase<hkRelocationInfo::Global>::getSize() const;
template int hkArrayBase<hkRelocationInfo::Local>::getSize() const;
template int hkPointerMap<void *, int, hkContainerHeapAllocator>::getWithDefault(void *, int) const;
template unsigned int hkPointerMap<void *, int, hkContainerHeapAllocator>::insert(void *, int);
#endif
