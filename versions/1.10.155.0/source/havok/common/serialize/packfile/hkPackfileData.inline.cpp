// The inline functions and templates of headers that the original's compiler wrote out for hkPackfileData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/serialize/packfile/hkpackfiledata.h"
#include "havok/source/common/serialize/resource/hkresource.h"

template void * hkPointerMap<void *, char const *, hkContainerHeapAllocator>::LoadCast<void *>(unsigned __int64);
template char const * hkPointerMap<void *, char const *, hkContainerHeapAllocator>::LoadCast<char const *>(unsigned __int64);
template void hkArrayUtil::constructWithArray<hkResource::Export>(hkResource::Export *, int, hkResource::Export const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkResource::Import>(hkResource::Import *, int, hkResource::Import const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkResource::Export>(hkResource::Export *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkResource::Import>(hkResource::Import *, int, hkTrait::TraitBool<0>);
template void hkDeallocate<void>(void *);
template hkArray<hkPackfileData::Chunk, hkContainerHeapAllocator>::hkArray<hkPackfileData::Chunk, hkContainerHeapAllocator>();
template hkArray<hkResource::Export, hkContainerHeapAllocator>::hkArray<hkResource::Export, hkContainerHeapAllocator>();
template hkArray<hkResource::Import, hkContainerHeapAllocator>::hkArray<hkResource::Import, hkContainerHeapAllocator>();
template hkArrayBase<hkPackfileData::Chunk>::hkArrayBase<hkPackfileData::Chunk>();
template hkArrayBase<hkResource::Export>::hkArrayBase<hkResource::Export>();
template hkArrayBase<hkResource::Import>::hkArrayBase<hkResource::Import>();
template hkPointerMap<void *, char const *, hkContainerHeapAllocator>::hkPointerMap<void *, char const *, hkContainerHeapAllocator>();
template hkArray<hkPackfileData::Chunk, hkContainerHeapAllocator>::~hkArray<hkPackfileData::Chunk, hkContainerHeapAllocator>();
template hkArray<hkResource::Export, hkContainerHeapAllocator>::~hkArray<hkResource::Export, hkContainerHeapAllocator>();
template hkArray<hkResource::Import, hkContainerHeapAllocator>::~hkArray<hkResource::Import, hkContainerHeapAllocator>();
template hkArrayBase<hkPackfileData::Chunk>::~hkArrayBase<hkPackfileData::Chunk>();
template hkArrayBase<hkResource::Export>::~hkArrayBase<hkResource::Export>();
template hkArrayBase<hkResource::Import>::~hkArrayBase<hkResource::Import>();
template hkPointerMap<void *, char const *, hkContainerHeapAllocator>::~hkPointerMap<void *, char const *, hkContainerHeapAllocator>();
template hkArray<hkResource::Export, hkContainerHeapAllocator> & hkArray<hkResource::Export, hkContainerHeapAllocator>::operator=(hkArray<hkResource::Export, hkContainerHeapAllocator> const &);
template hkArray<hkResource::Import, hkContainerHeapAllocator> & hkArray<hkResource::Import, hkContainerHeapAllocator>::operator=(hkArray<hkResource::Import, hkContainerHeapAllocator> const &);
template hkPackfileData::Chunk & hkArrayBase<hkPackfileData::Chunk>::operator[](int);
template hkResource::Export & hkArrayBase<hkResource::Export>::operator[](int);
template hkResource::Import & hkArrayBase<hkResource::Import>::operator[](int);
template void hkArrayBase<hkPackfileData::Chunk>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkResource::Export>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkResource::Import>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkResource::Export>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkResource::Import>::_reserve(hkMemoryAllocator &, int);
template hkVariant const * hkArrayBase<hkVariant>::begin() const;
template void hkArrayBase<hkResource::Export>::clear();
template void hkArrayBase<hkResource::Import>::clear();
template void hkPointerMap<void *, char const *, hkContainerHeapAllocator>::clear();
template void hkStringMap<hkTypeInfo const *, hkContainerHeapAllocator>::clear();
template void hkArray<hkPackfileData::Chunk, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkResource::Export, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkResource::Import, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkResource::Export>::copy(hkResource::Export *, hkResource::Export const *, int);
template void hkArrayBase<hkResource::Import>::copy(hkResource::Import *, hkResource::Import const *, int);
template hkArrayBase<hkResource::Export> & hkArrayBase<hkResource::Export>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkResource::Export> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkResource::Import> & hkArrayBase<hkResource::Import>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkResource::Import> const &, hkTrait::TraitBool<0>);
template hkVariant const * hkArrayBase<hkVariant>::end() const;
template Dummy * hkPointerMap<void *, char const *, hkContainerHeapAllocator>::getIterator() const;
template void * hkPointerMap<void *, char const *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkPointerMap<void *, char const *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkArrayBase<hkPackfileData::Chunk>::getSize() const;
template int hkArrayBase<hkResource::Export>::getSize() const;
template int hkArrayBase<hkResource::Import>::getSize() const;
template int hkStringMap<hkTypeInfo const *, hkContainerHeapAllocator>::getSize() const;
template char const * hkPointerMap<void *, char const *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template char const * hkPointerMap<void *, char const *, hkContainerHeapAllocator>::getWithDefault(void *, char const *) const;
template hkBool hkPointerMap<void *, char const *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkArrayBase<hkResource::Export>::removeAt(int);
template void hkArrayBase<hkResource::Import>::removeAt(int);
