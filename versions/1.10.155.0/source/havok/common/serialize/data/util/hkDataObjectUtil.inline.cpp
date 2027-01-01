// The inline functions and templates of headers that the original's compiler wrote out for hkDataObjectUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/data/util/hkdataobjecttonative.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/packfile/hkpackfiledata.h"

template unsigned __int64 hkPointerMap<void *, char const *, hkContainerHeapAllocator>::StoreCast<void *>(void *);
template unsigned __int64 hkPointerMap<void *, char const *, hkContainerHeapAllocator>::StoreCast<char const *>(char const *);
template void hkArrayUtil::constructWithCopy<hkPackfileData::Chunk>(hkPackfileData::Chunk *, int, hkPackfileData::Chunk const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkDataObject_Handle>(hkDataObject_Handle *, int, hkDataObject_Handle const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDataObjectToNative::Alloc>(hkDataObjectToNative::Alloc *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkPackfileData::Chunk>(hkPackfileData::Chunk *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDataObjectToNative::PointerInfo>(hkDataObjectToNative::PointerInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDataObject_Handle>(hkDataObject_Handle *, int, hkTrait::TraitBool<0>);
template hkPackfileData::Chunk const * hkAddByteOffsetConst<hkPackfileData::Chunk>(hkPackfileData::Chunk const *, __int64);
template hkDataObject_Handle const * hkAddByteOffsetConst<hkDataObject_Handle>(hkDataObject_Handle const *, __int64);
template hkArray<hkDataObjectToNative::Alloc, hkContainerTempAllocator>::hkArray<hkDataObjectToNative::Alloc, hkContainerTempAllocator>();
template hkArray<hkDataObjectToNative::PointerInfo, hkContainerTempAllocator>::hkArray<hkDataObjectToNative::PointerInfo, hkContainerTempAllocator>();
template hkArray<hkDataObject_Handle, hkContainerHeapAllocator>::hkArray<hkDataObject_Handle, hkContainerHeapAllocator>();
template hkArrayBase<hkDataObjectToNative::Alloc>::hkArrayBase<hkDataObjectToNative::Alloc>();
template hkArrayBase<hkDataObjectToNative::PointerInfo>::hkArrayBase<hkDataObjectToNative::PointerInfo>();
template hkArrayBase<hkDataObject_Handle>::hkArrayBase<hkDataObject_Handle>();
template hkRefPtr<hkClassNameRegistry const>::hkRefPtr(hkClassNameRegistry const *);
template hkRefPtr<hkPackfileData>::hkRefPtr<hkPackfileData>();
template hkArray<hkDataObjectToNative::Alloc, hkContainerTempAllocator>::~hkArray<hkDataObjectToNative::Alloc, hkContainerTempAllocator>();
template hkArray<hkDataObjectToNative::PointerInfo, hkContainerTempAllocator>::~hkArray<hkDataObjectToNative::PointerInfo, hkContainerTempAllocator>();
template hkArray<hkDataObject_Handle, hkContainerHeapAllocator>::~hkArray<hkDataObject_Handle, hkContainerHeapAllocator>();
template hkArrayBase<hkDataObjectToNative::Alloc>::~hkArrayBase<hkDataObjectToNative::Alloc>();
template hkArrayBase<hkDataObjectToNative::PointerInfo>::~hkArrayBase<hkDataObjectToNative::PointerInfo>();
template hkArrayBase<hkDataObject_Handle>::~hkArrayBase<hkDataObject_Handle>();
template hkRefPtr<hkPackfileData>::~hkRefPtr<hkPackfileData>();
template void hkRefPtr<hkPackfileData>::operator=(hkPackfileData *);
template hkDataObjectToNative::Alloc & hkArrayBase<hkDataObjectToNative::Alloc>::operator[](int);
template hkDataObjectToNative::Alloc const & hkArrayBase<hkDataObjectToNative::Alloc>::operator[](int) const;
template hkDataObjectToNative::PointerInfo const & hkArrayBase<hkDataObjectToNative::PointerInfo>::operator[](int) const;
template hkPackfileData * hkRefPtr<hkPackfileData>::operator->() const;
template unsigned __int64 hkPointerMapCast<void *, unsigned __int64>::StoreCast(void *);
template void hkArrayBase<hkDataObjectToNative::Alloc>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDataObjectToNative::PointerInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDataObject_Handle>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkPackfileData::Chunk>::_pushBack(hkMemoryAllocator &, hkPackfileData::Chunk const &);
template void hkArrayBase<hkDataObject_Handle>::_pushBack(hkMemoryAllocator &, hkDataObject_Handle const &);
template hkResult hkArrayBase<hkDataObjectToNative::PointerInfo>::_reserve(hkMemoryAllocator &, int);
template hkDataObject_Handle & hkArrayBase<hkDataObject_Handle>::back();
template hkVariant * hkArrayBase<hkVariant>::begin();
template void hkArrayBase<hkDataObjectToNative::Alloc>::clear();
template void hkArrayBase<hkPackfileData::Chunk>::clear();
template void hkArrayBase<hkDataObjectToNative::PointerInfo>::clear();
template void hkArrayBase<hkDataObject_Handle>::clear();
template void hkArray<hkDataObjectToNative::Alloc, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkDataObjectToNative::PointerInfo, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkDataObject_Handle, hkContainerHeapAllocator>::clearAndDeallocate();
template hkVariant * hkArrayBase<hkVariant>::end();
template int hkArrayBase<hkDataObjectToNative::Alloc>::getCapacity() const;
template int hkArrayBase<hkPackfileData::Chunk>::getCapacity() const;
template int hkArrayBase<hkDataObjectToNative::PointerInfo>::getCapacity() const;
template int hkArrayBase<hkDataObject_Handle>::getCapacity() const;
template int hkArrayBase<hkDataObjectToNative::Alloc>::getSize() const;
template int hkArrayBase<hkDataObjectToNative::PointerInfo>::getSize() const;
template int hkArrayBase<hkDataObject_Handle>::getSize() const;
template unsigned int hkPointerMap<void *, char const *, hkContainerHeapAllocator>::insert(void *, char const *);
template void hkArrayBase<hkDataObject_Handle>::popBack(int);
template void hkArray<void *, hkContainerHeapAllocator>::pushBack(void *const &);
template void hkArray<hkPackfileData::Chunk, hkContainerHeapAllocator>::pushBack(hkPackfileData::Chunk const &);
template void hkArray<hkDataObject_Handle, hkContainerHeapAllocator>::pushBack(hkDataObject_Handle const &);
template hkResult hkArray<hkDataObjectToNative::PointerInfo, hkContainerTempAllocator>::reserve(int);
template void hkRefPtr<hkPackfileData>::setAndDontIncrementRefCount(hkPackfileData *);
template hkPackfileData * hkRefPtr<hkPackfileData>::val() const;
