// The inline functions and templates of headers that the original's compiler wrote out for hkDataWorldCloner.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDataArray_Value;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/source/common/base/container/array/hkarray.h"

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkArrayUtil::construct<hkDataClass::Cinfo>(hkDataClass::Cinfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDataClass::Cinfo>(hkDataClass::Cinfo *, int, hkTrait::TraitBool<0>);
template hkArray<hkDataClass::Cinfo, hkContainerTempAllocator>::hkArray();
template hkArrayBase<hkDataClass::Cinfo>::hkArrayBase();
template hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::hkMap(void *, int);
template hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::hkMap(hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::InternalInitializer);
template hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::hkMapBase(hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::InternalInitializer);
template hkArray<hkDataClass::Cinfo, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<hkDataClass::Cinfo>::~hkArrayBase();
template void * hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void * hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::operator new(unsigned __int64, void *);
template void * hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::operator new(unsigned __int64);
template void * hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::operator new(unsigned __int64, void *);
template void hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::operator delete(void *, void *);
template void hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::operator delete(void *, void *);
template void hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::operator delete(void *, unsigned __int64);
template hkDataClass::Cinfo & hkArrayBase<hkDataClass::Cinfo>::operator[](int);
template void * hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::operator new[](unsigned __int64, void *);
template void * hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::operator new[](unsigned __int64, void *);
template void hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::operator delete[](void *, void *);
template void hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::operator delete[](void *, void *);
template void hkArrayBase<hkDataClass::Cinfo>::_clearAndDeallocate(hkMemoryAllocator &);
template hkDataClass::Cinfo & hkArrayBase<hkDataClass::Cinfo>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkDataClass::Cinfo>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkDataClass::Cinfo>::clear();
template void hkArray<hkDataClass::Cinfo, hkContainerTempAllocator>::clearAndDeallocate();
template hkDataClass::Cinfo & hkArray<hkDataClass::Cinfo, hkContainerTempAllocator>::expandOne();
template Dummy * hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::findOrInsertKey(hkDataObject_Handle, int);
template int hkArrayBase<hkDataClass::Cinfo>::getCapacity() const;
template int hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::getCapacity() const;
template Dummy * hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::getIterator() const;
template hkDataObject_Handle hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::getKey(Dummy *) const;
template void * hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::getMemStart() const;
template Dummy * hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::getNext(Dummy *) const;
template int hkArrayBase<hkDataClass::Cinfo>::getSize() const;
template int hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::getSize() const;
template hkBool hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::hasKey(hkDataObject_Handle) const;
template unsigned int hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::isPower2(unsigned int);
template hkBool hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::isValid(Dummy *) const;
template hkResult hkArray<hkDataClass::Cinfo, hkContainerTempAllocator>::reserve(int);
template void hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::setValue(Dummy *, int);
template unsigned int hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::tryInsert(hkDataObject_Handle, int, hkResult &);
template hkBool hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::wasReallocated() const;
