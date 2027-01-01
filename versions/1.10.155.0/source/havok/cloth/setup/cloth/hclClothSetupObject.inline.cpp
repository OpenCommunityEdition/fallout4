// The inline functions and templates of headers that the original's compiler wrote out for hclClothSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/pointermultimap/hkpointermultimap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template hclOperator const * hkPointerMultiMap<unsigned int, hclOperator const *>::LoadCast<hclOperator const *>(unsigned __int64);
template hclOperator const * hkPointerMultiMap<hkReferencedObject const *, hclOperator const *>::LoadCast<hclOperator const *>(unsigned __int64);
template hkReferencedObject const * hkPointerMultiMap<hclOperator const *, hkReferencedObject const *>::LoadCast<hkReferencedObject const *>(unsigned __int64);
template unsigned __int64 hkPointerMultiMap<unsigned int, hclOperator const *>::StoreCast<unsigned int>(unsigned int);
template unsigned __int64 hkPointerMultiMap<unsigned int, hclOperator const *>::StoreCast<hclOperator const *>(hclOperator const *);
template unsigned __int64 hkPointerMultiMap<hclOperator const *, hkReferencedObject const *>::StoreCast<hclOperator const *>(hclOperator const *);
template unsigned __int64 hkPointerMultiMap<hkReferencedObject const *, hclOperator const *>::StoreCast<hclOperator const *>(hclOperator const *);
template unsigned __int64 hkPointerMultiMap<hclOperator const *, hkReferencedObject const *>::StoreCast<hkReferencedObject const *>(hkReferencedObject const *);
template unsigned __int64 hkPointerMultiMap<hkReferencedObject const *, hclOperator const *>::StoreCast<hkReferencedObject const *>(hkReferencedObject const *);













template hkArray<hkReferencedObject const *, hkContainerHeapAllocator>::hkArray();





template hkArrayBase<hkReferencedObject const *>::hkArrayBase();
template hkPointerMultiMap<unsigned int, hclOperator const *>::hkPointerMultiMap();
template hkPointerMultiMap<hclOperator const *, hkReferencedObject const *>::hkPointerMultiMap();
template hkPointerMultiMap<hkReferencedObject const *, hclOperator const *>::hkPointerMultiMap();
template hkArray<hkReferencedObject const *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkReferencedObject const *>::~hkArrayBase();







template hkReferencedObject const *& hkArrayBase<hkReferencedObject const *>::operator[](int);
template hkReferencedObject const *const & hkArrayBase<hkReferencedObject const *>::operator[](int) const;
template hclOperator const * hkPointerMapCast<hclOperator const *, unsigned __int64>::LoadCast(unsigned __int64);
template hkReferencedObject const * hkPointerMapCast<hkReferencedObject const *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hclOperator const *, unsigned __int64>::StoreCast(hclOperator const *);
template unsigned __int64 hkPointerMapCast<hkReferencedObject const *, unsigned __int64>::StoreCast(hkReferencedObject const *);
template void hkArrayBase<hkReferencedObject const *>::_clearAndDeallocate(hkMemoryAllocator &);


template void hkArrayBase<hclOperator const *>::_pushBack(hkMemoryAllocator &, hclOperator const *const &);



template void hkArrayBase<hkReferencedObject const *>::_pushBack(hkMemoryAllocator &, hkReferencedObject const *const &);
template void hkArrayBase<hkReferencedObject const *>::clear();
template void hkArray<hkReferencedObject const *, hkContainerHeapAllocator>::clearAndDeallocate();
template Dummy * hkPointerMultiMap<unsigned int, hclOperator const *>::findKey(unsigned int) const;
template Dummy * hkPointerMultiMap<hclOperator const *, hkReferencedObject const *>::findKey(hclOperator const *) const;
template Dummy * hkPointerMultiMap<hkReferencedObject const *, hclOperator const *>::findKey(hkReferencedObject const *) const;
template Dummy * hkPointerMultiMap<hclOperator const *, hkReferencedObject const *>::findKeyWithValue(hclOperator const *, hkReferencedObject const *) const;
template Dummy * hkPointerMultiMap<hkReferencedObject const *, hclOperator const *>::findKeyWithValue(hkReferencedObject const *, hclOperator const *) const;
template int hkArrayBase<hkReferencedObject const *>::getCapacity() const;
template Dummy * hkPointerMultiMap<unsigned int, hclOperator const *>::getIterator() const;
template Dummy * hkPointerMultiMap<unsigned int, hclOperator const *>::getNext(Dummy *) const;
template Dummy * hkPointerMultiMap<unsigned int, hclOperator const *>::getNext(Dummy *, unsigned int) const;
template Dummy * hkPointerMultiMap<hclOperator const *, hkReferencedObject const *>::getNext(Dummy *, hclOperator const *) const;
template Dummy * hkPointerMultiMap<hkReferencedObject const *, hclOperator const *>::getNext(Dummy *, hkReferencedObject const *) const;





template int hkArrayBase<hkReferencedObject const *>::getSize() const;
template hclOperator const * hkPointerMultiMap<unsigned int, hclOperator const *>::getValue(Dummy *) const;
template hkReferencedObject const * hkPointerMultiMap<hclOperator const *, hkReferencedObject const *>::getValue(Dummy *) const;
template hclOperator const * hkPointerMultiMap<hkReferencedObject const *, hclOperator const *>::getValue(Dummy *) const;

template void hkPointerMultiMap<unsigned int, hclOperator const *>::insert(unsigned int, hclOperator const *);
template void hkPointerMultiMap<hclOperator const *, hkReferencedObject const *>::insert(hclOperator const *, hkReferencedObject const *);
template void hkPointerMultiMap<hkReferencedObject const *, hclOperator const *>::insert(hkReferencedObject const *, hclOperator const *);
template hkBool hkPointerMultiMap<unsigned int, hclOperator const *>::isValid(Dummy *) const;
template hkBool hkPointerMultiMap<hclOperator const *, hkReferencedObject const *>::isValid(Dummy *) const;
template hkBool hkPointerMultiMap<hkReferencedObject const *, hclOperator const *>::isValid(Dummy *) const;


template void hkArray<hclOperator const *, hkContainerHeapAllocator>::pushBack(hclOperator const *const &);



template void hkArray<hkReferencedObject const *, hkContainerHeapAllocator>::pushBack(hkReferencedObject const *const &);
