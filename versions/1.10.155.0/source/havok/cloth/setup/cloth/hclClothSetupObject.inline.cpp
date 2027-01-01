// The inline functions and templates of headers that the original's compiler wrote out for hclClothSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#endif

#ifdef BETAVERSION
template hkArray<hkReferencedObject const *, hkContainerHeapAllocator>::hkArray<hkReferencedObject const *, hkContainerHeapAllocator>();
template hkArrayBase<hkReferencedObject const *>::hkArrayBase<hkReferencedObject const *>();
template hkArray<hkReferencedObject const *, hkContainerHeapAllocator>::~hkArray<hkReferencedObject const *, hkContainerHeapAllocator>();
template hkArrayBase<hkReferencedObject const *>::~hkArrayBase<hkReferencedObject const *>();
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
template int hkArrayBase<hkReferencedObject const *>::getCapacity() const;
template int hkArrayBase<hkReferencedObject const *>::getSize() const;
template void hkArray<hclOperator const *, hkContainerHeapAllocator>::pushBack(hclOperator const *const &);
template void hkArray<hkReferencedObject const *, hkContainerHeapAllocator>::pushBack(hkReferencedObject const *const &);
#endif
