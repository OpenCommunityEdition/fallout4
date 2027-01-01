// The inline functions and templates of headers that the original's compiler wrote out for hkBinaryTagfileWriter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDataObject;
class __declspec(dllexport) hkDataArray;
class __declspec(dllexport) hkDataArray_Value;
class __declspec(dllexport) hkDataObject_Value;
class __declspec(dllexport) hkDataClass;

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
#include "havok/common/serialize/tagfile/binary/hkbinarytagfilewriter.h"
#include "havok/common/serialize/tagfile/binary/hkbinarytagfilewriter.local.h"
#include "havok/source/common/base/container/array/hkarray.h"

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkArrayUtil::construct<hkDataObject *>(hkDataObject **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<Writer::ObjectDetails>(Writer::ObjectDetails *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<Writer::TodoItem>(Writer::TodoItem *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDataObject *>(hkDataObject **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<Writer::ObjectDetails>(Writer::ObjectDetails *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<Writer::TodoItem>(Writer::TodoItem *, int, hkTrait::TraitBool<0>);
template hkArray<unsigned char, hkContainerTempAllocator>::hkArray(unsigned char *, int, int);
template hkArray<hkDataObject *, hkContainerTempAllocator>::hkArray();
template hkArray<Writer::ObjectDetails, hkContainerTempAllocator>::hkArray();
template hkArray<Writer::TodoItem, hkContainerTempAllocator>::hkArray();
template hkArrayBase<hkDataObject *>::hkArrayBase();
template hkArrayBase<Writer::ObjectDetails>::hkArrayBase();
template hkArrayBase<Writer::TodoItem>::hkArrayBase();
template hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::hkMap(int);
template hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::hkMap(void *, int);
template hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::hkMap(hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::InternalInitializer);
template hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::hkMapBase(hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::InternalInitializer);
template hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::hkMapBase();
template hkArray<hkDataObject *, hkContainerTempAllocator>::~hkArray();
template hkArray<Writer::ObjectDetails, hkContainerTempAllocator>::~hkArray();
template hkArray<Writer::TodoItem, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<hkDataObject *>::~hkArrayBase();
template hkArrayBase<Writer::ObjectDetails>::~hkArrayBase();
template hkArrayBase<Writer::TodoItem>::~hkArrayBase();
template void * hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void * hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::operator new(unsigned __int64, void *);
template void * hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::operator new(unsigned __int64);
template void * hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::operator new(unsigned __int64, void *);
template void hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::operator delete(void *, void *);
template void hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::operator delete(void *, void *);
template void hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::operator delete(void *, unsigned __int64);
template hkDataObject *& hkArrayBase<hkDataObject *>::operator[](int);
template Writer::ObjectDetails & hkArrayBase<Writer::ObjectDetails>::operator[](int);
template void * hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::operator new[](unsigned __int64, void *);
template void * hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::operator new[](unsigned __int64, void *);
template void hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::operator delete[](void *, void *);
template void hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::operator delete[](void *, void *);
template void hkArrayBase<hkDataObject *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<Writer::ObjectDetails>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<Writer::TodoItem>::_clearAndDeallocate(hkMemoryAllocator &);
template hkDataObject *& hkArrayBase<hkDataObject *>::_expandOne(hkMemoryAllocator &);
template Writer::ObjectDetails & hkArrayBase<Writer::ObjectDetails>::_expandOne(hkMemoryAllocator &);
template Writer::TodoItem & hkArrayBase<Writer::TodoItem>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<Writer::ObjectDetails>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<Writer::TodoItem>::_reserve(hkMemoryAllocator &, int);
template Writer::TodoItem & hkArrayBase<Writer::TodoItem>::back();
template void hkArrayBase<hkDataObject *>::clear();
template void hkArrayBase<Writer::ObjectDetails>::clear();
template void hkArrayBase<Writer::TodoItem>::clear();
template void hkArray<hkDataObject *, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<Writer::ObjectDetails, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<Writer::TodoItem, hkContainerTempAllocator>::clearAndDeallocate();
template unsigned char * hkArray<unsigned char, hkContainerTempAllocator>::expandBy(int);
template hkDataObject *& hkArray<hkDataObject *, hkContainerTempAllocator>::expandOne();
template Writer::ObjectDetails & hkArray<Writer::ObjectDetails, hkContainerTempAllocator>::expandOne();
template Writer::TodoItem & hkArray<Writer::TodoItem, hkContainerTempAllocator>::expandOne();
template Dummy * hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::findOrInsertKey(hkDataObject_Handle, int);
template int hkArrayBase<hkDataObject *>::getCapacity() const;
template int hkArrayBase<Writer::ObjectDetails>::getCapacity() const;
template int hkArrayBase<Writer::TodoItem>::getCapacity() const;
template int hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::getCapacity() const;
template hkDataObject_Handle hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::getKey(Dummy *) const;
template void * hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::getMemStart() const;
template int hkArrayBase<hkDataObject *>::getSize() const;
template int hkArrayBase<Writer::ObjectDetails>::getSize() const;
template int hkArrayBase<Writer::TodoItem>::getSize() const;
template int hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::getSize() const;
template int hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::getValue(Dummy *) const;
template hkBool hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::hasKey(hkDataObject_Handle) const;
template unsigned int hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::insert(hkDataObject_Handle, int);
template unsigned int hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::isPower2(unsigned int);
template hkBool hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::isValid(Dummy *) const;
template void hkArrayBase<Writer::TodoItem>::popBack(int);
template hkResult hkArray<Writer::ObjectDetails, hkContainerTempAllocator>::reserve(int);
template hkResult hkArray<Writer::TodoItem, hkContainerTempAllocator>::reserve(int);
template void hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::reserve(int);
template void hkArray<unsigned char, hkContainerTempAllocator>::setSize(int, unsigned char const &);
template void hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::setValue(Dummy *, int);
template unsigned int hkMap<hkDataObject_Handle, int, Writer::HandleOps, hkContainerHeapAllocator>::tryInsert(hkDataObject_Handle, int, hkResult &);
template hkBool hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::wasReallocated() const;
