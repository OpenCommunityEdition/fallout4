// The inline functions and templates of headers that the original's compiler wrote out for hkFindUniquePositionsUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkfinduniquepositionsutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template int hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template unsigned __int64 hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::StoreCast<unsigned int>(unsigned int);
template void hkArrayUtil::construct<hkFindUniquePositionsUtil::Entry>(hkFindUniquePositionsUtil::Entry *, int, hkTrait::TraitBool<1>);
template hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::hkPointerMap(void *, int);
template void * hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::operator new(unsigned __int64, void *);
template hkFindUniquePositionsUtil::Entry & hkArrayBase<hkFindUniquePositionsUtil::Entry>::operator[](int);
template hkFindUniquePositionsUtil::Entry const & hkArrayBase<hkFindUniquePositionsUtil::Entry>::operator[](int) const;
template hkFindUniquePositionsUtil::Entry & hkArrayBase<hkFindUniquePositionsUtil::Entry>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkFindUniquePositionsUtil::Entry>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkFindUniquePositionsUtil::Entry>::_setData(hkFindUniquePositionsUtil::Entry *, int, int, hkTrait::TraitBool<1>);
template void hkArrayBase<hkFindUniquePositionsUtil::Entry>::_setDataUnchecked(hkFindUniquePositionsUtil::Entry *, int, int);
template void hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::clear();
template hkFindUniquePositionsUtil::Entry & hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>::expandOne();
template Dummy * hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::findKey(unsigned int) const;
template int hkArrayBase<hkFindUniquePositionsUtil::Entry>::getSize() const;
template int hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::getSizeInBytesFor(int);
template int hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::getValue(Dummy *) const;
template unsigned int hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::insert(unsigned int, int);
template hkBool hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkResult hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>::reserve(int);
template void hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::reserve(int);
template void hkArrayBase<hkFindUniquePositionsUtil::Entry>::setDataUserFree(hkFindUniquePositionsUtil::Entry *, int, int);
