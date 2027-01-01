// The inline functions and templates of headers that the original's compiler wrote out for hkTypeManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkTypeManager;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template void hkArrayUtil::constructWithCopy<hkTypeManager::Type *>(hkTypeManager::Type **, int, hkTypeManager::Type *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkTypeManager::Type *>(hkTypeManager::Type **, int, hkTrait::TraitBool<1>);
template hkArray<hkTypeManager::Type *, hkContainerHeapAllocator>::hkArray(hkTypeManager::Type **, int, int);
template hkArray<hkTypeManager::Type *, hkContainerHeapAllocator>::hkArray<hkTypeManager::Type *, hkContainerHeapAllocator>();
template hkArrayBase<hkTypeManager::Type *>::hkArrayBase(hkTypeManager::Type **, int, int);
template hkArrayBase<hkTypeManager::Type *>::hkArrayBase<hkTypeManager::Type *>();
template hkInplaceArray<hkTypeManager::Type *, 16, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>();
template hkArray<hkTypeManager::Type *, hkContainerHeapAllocator>::~hkArray<hkTypeManager::Type *, hkContainerHeapAllocator>();
template hkArrayBase<hkTypeManager::Type *>::~hkArrayBase<hkTypeManager::Type *>();
template hkInplaceArray<hkTypeManager::Type *, 16, hkContainerHeapAllocator>::~hkInplaceArray<hkTypeManager::Type *, 16, hkContainerHeapAllocator>();
template hkStorageStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::~hkStorageStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>();
template hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::~hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>();
template hkTypeManager::Type *& hkArrayBase<hkTypeManager::Type *>::operator[](int);
template hkTypeManager::Type * hkPointerMapCast<hkTypeManager::Type *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkTypeManager::Type *, unsigned __int64>::StoreCast(hkTypeManager::Type *);
template void hkArrayBase<hkTypeManager::Type *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTypeManager::Type *>::_pushBack(hkMemoryAllocator &, hkTypeManager::Type *const &);
template hkTypeManager::Type *& hkArrayBase<hkTypeManager::Type *>::back();
template void hkArrayBase<hkTypeManager::Type *>::clear();
template void hkStorageStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::clear();
template void hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::clear();
template void hkArray<hkTypeManager::Type *, hkContainerHeapAllocator>::clearAndDeallocate();
template Dummy * hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::findKey(char const *) const;
template int hkArrayBase<hkTypeManager::Type *>::getCapacity() const;
template Dummy * hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::getIterator() const;
template char const * hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkArrayBase<hkTypeManager::Type *>::getSize() const;
template hkTypeManager::Type * hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::getWithDefault(char const *, hkTypeManager::Type *) const;
template char const * hkStorageStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::insert(char const *, hkTypeManager::Type *);
template void hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::insert(char const *, hkTypeManager::Type *);
template hkBool hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkArray<hkTypeManager::Type *, hkContainerHeapAllocator>::pushBack(hkTypeManager::Type *const &);
template hkResult hkStorageStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::remove(char const *);
template void hkStorageStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::remove(Dummy *);
template void hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::remove(Dummy *);
template void hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::setValue(Dummy *, hkTypeManager::Type *);
