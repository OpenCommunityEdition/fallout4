// The inline functions and templates of headers that the original's compiler wrote out for hkTypeManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkFreeList;
class __declspec(dllexport) hkTypeManager;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/pointermultimap/hkmultimap.h"
#include "havok/common/base/container/pointermultimap/hkpointermultimap.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/container/pointermultimap/hkmultimap.h"
#include "havok/source/common/base/memory/allocator/freelist/hkfreelist.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkTypeManager::Type * hkPointerMultiMap<unsigned int, hkTypeManager::Type *>::LoadCast<hkTypeManager::Type *>(unsigned __int64);
template unsigned __int64 hkPointerMultiMap<unsigned int, hkTypeManager::Type *>::StoreCast<unsigned int>(unsigned int);
template unsigned __int64 hkPointerMultiMap<unsigned int, hkTypeManager::Type *>::StoreCast<hkTypeManager::Type *>(hkTypeManager::Type *);
template void hkArrayUtil::constructWithCopy<hkTypeManager::Type *>(hkTypeManager::Type **, int, hkTypeManager::Type *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkTypeManager::Type *>(hkTypeManager::Type **, int, hkTrait::TraitBool<1>);
template hkArray<hkTypeManager::Type *, hkContainerHeapAllocator>::hkArray(hkTypeManager::Type **, int, int);
template hkArray<hkTypeManager::Type *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkTypeManager::Type *>::hkArrayBase(hkTypeManager::Type **, int, int);
template hkArrayBase<hkTypeManager::Type *>::hkArrayBase();
template hkInplaceArray<hkTypeManager::Type *, 16, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkPointerMultiMap<unsigned int, hkTypeManager::Type *>::hkPointerMultiMap();
template hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::hkStringMap();
template hkArray<hkTypeManager::Type *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkTypeManager::Type *>::~hkArrayBase();
template hkInplaceArray<hkTypeManager::Type *, 16, hkContainerHeapAllocator>::~hkInplaceArray();
template hkStorageStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::~hkStorageStringMap();
template hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::~hkStringMap();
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
template unsigned int hkMultiMapOperations<unsigned __int64>::equal(unsigned __int64, unsigned __int64);
template Dummy * hkPointerMultiMap<unsigned int, hkTypeManager::Type *>::findKey(unsigned int) const;
template Dummy * hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::findKey(char const *) const;
template int hkArrayBase<hkTypeManager::Type *>::getCapacity() const;
template Dummy * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkPointerMultiMap<unsigned int, hkTypeManager::Type *>::getIterator() const;
template Dummy * hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::getIterator() const;
template char const * hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::getNext(Dummy *, unsigned __int64) const;
template Dummy * hkPointerMultiMap<unsigned int, hkTypeManager::Type *>::getNext(Dummy *) const;
template Dummy * hkPointerMultiMap<unsigned int, hkTypeManager::Type *>::getNext(Dummy *, unsigned int) const;
template Dummy * hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkArrayBase<hkTypeManager::Type *>::getSize() const;
template unsigned __int64 hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkTypeManager::Type * hkPointerMultiMap<unsigned int, hkTypeManager::Type *>::getValue(Dummy *) const;
template hkTypeManager::Type * hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::getWithDefault(char const *, hkTypeManager::Type *) const;
template void hkPointerMultiMap<unsigned int, hkTypeManager::Type *>::insert(unsigned int, hkTypeManager::Type *);
template char const * hkStorageStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::insert(char const *, hkTypeManager::Type *);
template void hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::insert(char const *, hkTypeManager::Type *);
template hkBool hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::isValid(Dummy *) const;
template unsigned int hkMultiMapOperations<unsigned __int64>::isValid(unsigned __int64);
template hkBool hkPointerMultiMap<unsigned int, hkTypeManager::Type *>::isValid(Dummy *) const;
template hkBool hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template struct Emit<hkBool (hkTypeManager::Type::*)() const, &hkTypeManager::Type::isValid>;
template void hkArray<hkTypeManager::Type *, hkContainerHeapAllocator>::pushBack(hkTypeManager::Type *const &);
template hkResult hkPointerMultiMap<unsigned int, hkTypeManager::Type *>::remove(unsigned int, hkTypeManager::Type *);
template hkResult hkStorageStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::remove(char const *);
template void hkStorageStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::remove(Dummy *);
template void hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::remove(Dummy *);
template void hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>::setValue(Dummy *, hkTypeManager::Type *);
