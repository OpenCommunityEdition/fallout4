// The inline functions and templates of headers that the original's compiler wrote out for hkDeepCopier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkOstream;
#ifdef BETAVERSION
class __declspec(dllexport) hkRelocationInfo;
#endif

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/copier/hkdeepcopier.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#ifdef BETAVERSION
#include "havok/common/serialize/serialize/hkrelocationinfo.h"
#endif

template unsigned __int64 hkPointerMap<void const *, void *, hkContainerHeapAllocator>::StoreCast<void *>(void *);
template unsigned __int64 hkPointerMap<void const *, void *, hkContainerHeapAllocator>::StoreCast<void const *>(void const *);
template void hkArrayUtil::destruct<Copy>(Copy *, int, hkTrait::TraitBool<0>);
template hkArray<Copy, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<Copy>::hkArrayBase();
template hkPointerMap<void *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkArray<Copy, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<Copy>::~hkArrayBase();
template hkPointerMap<void *, int, hkContainerHeapAllocator>::~hkPointerMap();
template Copy & hkArrayBase<Copy>::operator[](int);
template void hkArrayBase<Copy>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<Copy>::_pushBack(hkMemoryAllocator &, Copy const &);
template void hkArrayBase<Copy>::clear();
template void hkArray<Copy, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<Copy>::getCapacity() const;
template int hkArrayBase<Copy>::getSize() const;
template void * hkPointerMap<void const *, void *, hkContainerHeapAllocator>::getWithDefault(void const *, void *) const;
template unsigned int hkPointerMap<void const *, void *, hkContainerHeapAllocator>::insert(void const *, void *);
template void hkArray<Copy, hkContainerHeapAllocator>::pushBack(Copy const &);

#ifdef BETAVERSION
template int hkPointerMap<void *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template unsigned __int64 hkPointerMap<void *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<void *, int, hkContainerHeapAllocator>::StoreCast<void *>(void *);
template void hkArrayUtil::destruct<hkRelocationInfo::Finish>(hkRelocationInfo::Finish *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRelocationInfo::Global>(hkRelocationInfo::Global *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRelocationInfo::Import>(hkRelocationInfo::Import *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRelocationInfo::Local>(hkRelocationInfo::Local *, int, hkTrait::TraitBool<1>);
template hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkRelocationInfo::Finish>::hkArrayBase();
template hkArrayBase<hkRelocationInfo::Global>::hkArrayBase();
template hkArrayBase<hkRelocationInfo::Import>::hkArrayBase();
template hkArrayBase<hkRelocationInfo::Local>::hkArrayBase();
template hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRelocationInfo::Finish>::~hkArrayBase();
template hkArrayBase<hkRelocationInfo::Global>::~hkArrayBase();
template hkArrayBase<hkRelocationInfo::Import>::~hkArrayBase();
template hkArrayBase<hkRelocationInfo::Local>::~hkArrayBase();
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
