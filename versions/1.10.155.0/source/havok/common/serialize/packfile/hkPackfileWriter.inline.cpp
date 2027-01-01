// The inline functions and templates of headers that the original's compiler wrote out for hkPackfileWriter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkPackfileWriter;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/copier/hkobjectcopier.h"
#include "havok/common/serialize/serialize/hkrelocationinfo.h"
#include "havok/common/serialize/util/hkserializemultimap.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/serialize/packfile/hkpackfilewriter.h"

template int hkPointerMap<void const *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template unsigned int hkPointerMap<void const *, unsigned int, hkContainerHeapAllocator>::LoadCast<unsigned int>(unsigned __int64);
template unsigned __int64 hkPointerMap<void const *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<void const *, unsigned int, hkContainerHeapAllocator>::StoreCast<unsigned int>(unsigned int);
template unsigned __int64 hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::StoreCast<char const *>(char const *);
template unsigned __int64 hkPointerMap<void const *, int, hkContainerHeapAllocator>::StoreCast<void const *>(void const *);
template unsigned __int64 hkPointerMap<void const *, unsigned int, hkContainerHeapAllocator>::StoreCast<void const *>(void const *);
template unsigned __int64 hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::StoreCast<void const *>(void const *);
template unsigned __int64 hkPointerMap<void const *, void const *, hkContainerHeapAllocator>::StoreCast<void const *>(void const *);
template void hkArrayUtil::construct<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value>(hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<char *>(char **, int, char *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkPackfileWriter::PendingWrite>(hkPackfileWriter::PendingWrite *, int, hkPackfileWriter::PendingWrite const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<char *>(char **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRelocationInfo::Finish>(hkRelocationInfo::Finish *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRelocationInfo::Global>(hkRelocationInfo::Global *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRelocationInfo::Import>(hkRelocationInfo::Import *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRelocationInfo::Local>(hkRelocationInfo::Local *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkPackfileWriter::PendingWrite>(hkPackfileWriter::PendingWrite *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value>(hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value *, int, hkTrait::TraitBool<1>);
template hkPackfileWriter::PendingWrite const * hkAddByteOffsetConst<hkPackfileWriter::PendingWrite>(hkPackfileWriter::PendingWrite const *, __int64);
template hkArray<char *, hkContainerHeapAllocator>::hkArray<char *, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator>::hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator>();
template hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator>::hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator>();
template hkArray<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::hkArray<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>();
template hkArrayBase<char *>::hkArrayBase<char *>();
template hkArrayBase<hkRelocationInfo::Finish>::hkArrayBase<hkRelocationInfo::Finish>();
template hkArrayBase<hkRelocationInfo::Global>::hkArrayBase<hkRelocationInfo::Global>();
template hkArrayBase<hkRelocationInfo::Import>::hkArrayBase<hkRelocationInfo::Import>();
template hkArrayBase<hkRelocationInfo::Local>::hkArrayBase<hkRelocationInfo::Local>();
template hkArrayBase<hkPackfileWriter::PendingWrite>::hkArrayBase<hkPackfileWriter::PendingWrite>();
template hkArrayBase<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value>::hkArrayBase<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value>();
template hkPointerMap<void const *, int, hkContainerHeapAllocator>::hkPointerMap<void const *, int, hkContainerHeapAllocator>();
template hkPointerMap<void const *, unsigned int, hkContainerHeapAllocator>::hkPointerMap<void const *, unsigned int, hkContainerHeapAllocator>();
template hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::hkPointerMap<void const *, char const *, hkContainerHeapAllocator>();
template hkPointerMap<void const *, void const *, hkContainerHeapAllocator>::hkPointerMap<void const *, void const *, hkContainerHeapAllocator>();
template hkStringMap<unsigned int, hkContainerHeapAllocator>::hkStringMap<unsigned int, hkContainerHeapAllocator>();
template hkArray<char *, hkContainerHeapAllocator>::~hkArray<char *, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::~hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::~hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::~hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>();
template hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator>::~hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator>();
template hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator>::~hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator>();
template hkArray<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::~hkArray<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>();
template hkArrayBase<char *>::~hkArrayBase<char *>();
template hkArrayBase<hkRelocationInfo::Finish>::~hkArrayBase<hkRelocationInfo::Finish>();
template hkArrayBase<hkRelocationInfo::Global>::~hkArrayBase<hkRelocationInfo::Global>();
template hkArrayBase<hkRelocationInfo::Import>::~hkArrayBase<hkRelocationInfo::Import>();
template hkArrayBase<hkRelocationInfo::Local>::~hkArrayBase<hkRelocationInfo::Local>();
template hkArrayBase<hkPackfileWriter::PendingWrite>::~hkArrayBase<hkPackfileWriter::PendingWrite>();
template hkArrayBase<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value>::~hkArrayBase<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value>();
template hkPointerMap<void const *, int, hkContainerHeapAllocator>::~hkPointerMap<void const *, int, hkContainerHeapAllocator>();
template hkPointerMap<void const *, unsigned int, hkContainerHeapAllocator>::~hkPointerMap<void const *, unsigned int, hkContainerHeapAllocator>();
template hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::~hkPointerMap<void const *, char const *, hkContainerHeapAllocator>();
template hkPointerMap<void const *, void const *, hkContainerHeapAllocator>::~hkPointerMap<void const *, void const *, hkContainerHeapAllocator>();
template char *& hkArrayBase<char *>::operator[](int);
template hkRelocationInfo::Global & hkArrayBase<hkRelocationInfo::Global>::operator[](int);
template hkPackfileWriter::PendingWrite & hkArrayBase<hkPackfileWriter::PendingWrite>::operator[](int);
template hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value & hkArrayBase<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value>::operator[](int);
template unsigned __int64 hkPointerMapCast<char const *, unsigned __int64>::StoreCast(char const *);
template void hkArrayBase<char *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRelocationInfo::Finish>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRelocationInfo::Global>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRelocationInfo::Import>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRelocationInfo::Local>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkPackfileWriter::PendingWrite>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value>::_clearAndDeallocate(hkMemoryAllocator &);
template hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value & hkArrayBase<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<char *>::_pushBack(hkMemoryAllocator &, char *const &);
template void hkArrayBase<hkPackfileWriter::PendingWrite>::_pushBack(hkMemoryAllocator &, hkPackfileWriter::PendingWrite const &);
template void hkArrayBase<char *>::clear();
template void hkArrayBase<hkRelocationInfo::Finish>::clear();
template void hkArrayBase<hkRelocationInfo::Global>::clear();
template void hkArrayBase<hkRelocationInfo::Import>::clear();
template void hkArrayBase<hkRelocationInfo::Local>::clear();
template void hkArrayBase<hkPackfileWriter::PendingWrite>::clear();
template void hkArrayBase<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value>::clear();
template void hkArray<char *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::clearAndDeallocate();
template hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value & hkArray<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<char *>::getCapacity() const;
template int hkArrayBase<hkRelocationInfo::Finish>::getCapacity() const;
template int hkArrayBase<hkRelocationInfo::Global>::getCapacity() const;
template int hkArrayBase<hkRelocationInfo::Import>::getCapacity() const;
template int hkArrayBase<hkRelocationInfo::Local>::getCapacity() const;
template int hkArrayBase<hkPackfileWriter::PendingWrite>::getCapacity() const;
template int hkArrayBase<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value>::getCapacity() const;
template int hkArrayBase<char *>::getSize() const;
template int hkArrayBase<hkRelocationInfo::Global>::getSize() const;
template int hkArrayBase<hkPackfileWriter::PendingWrite>::getSize() const;
template int hkArrayBase<hkSerializeMultiMap<void const *, int, hkPointerMap<void const *, int, hkContainerHeapAllocator>>::Value>::getSize() const;
template int hkPointerMap<void const *, int, hkContainerHeapAllocator>::getWithDefault(void const *, int) const;
template unsigned int hkPointerMap<void const *, unsigned int, hkContainerHeapAllocator>::getWithDefault(void const *, unsigned int) const;
template unsigned int hkStringMap<unsigned int, hkContainerHeapAllocator>::getWithDefault(char const *, unsigned int) const;
template hkBool hkPointerMap<void const *, int, hkContainerHeapAllocator>::hasKey(void const *) const;
template hkBool hkPointerMap<void const *, unsigned int, hkContainerHeapAllocator>::hasKey(void const *) const;
template unsigned int hkPointerMap<void const *, int, hkContainerHeapAllocator>::insert(void const *, int);
template unsigned int hkPointerMap<void const *, unsigned int, hkContainerHeapAllocator>::insert(void const *, unsigned int);
template unsigned int hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::insert(void const *, char const *);
template unsigned int hkPointerMap<void const *, void const *, hkContainerHeapAllocator>::insert(void const *, void const *);
template void hkStringMap<int, hkContainerHeapAllocator>::insert(char const *, int);
template void hkStringMap<unsigned int, hkContainerHeapAllocator>::insert(char const *, unsigned int);
template void hkArray<char *, hkContainerHeapAllocator>::pushBack(char *const &);
template void hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator>::pushBack(hkPackfileWriter::PendingWrite const &);
template void hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>::setAll(unsigned int);
