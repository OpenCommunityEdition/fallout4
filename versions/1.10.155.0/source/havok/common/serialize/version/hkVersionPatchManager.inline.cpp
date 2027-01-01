// The inline functions and templates of headers that the original's compiler wrote out for hkVersionPatchManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVersionPatchManager;
class __declspec(dllexport) hkDefaultClassWrapper;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/util/hkserializemultimap.h"
#include "havok/common/serialize/version/hkversionpatchmanager.h"
#include "havok/common/serialize/version/hkversionpatchmanager.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"

template int hkPointerMap<char const *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template unsigned __int64 hkPointerMap<char const *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<char const *, int, hkContainerHeapAllocator>::StoreCast<char const *>(char const *);
template void hkArrayUtil::construct<hkVersionPatchManager::PatchInfo const *>(hkVersionPatchManager::PatchInfo const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value>(hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value>(hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value>(hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<UidItem>(UidItem *, int, UidItem const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkVersionPatchManager::PatchInfo const *>(hkVersionPatchManager::PatchInfo const **, int, hkVersionPatchManager::PatchInfo const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<UidItem>(UidItem *, int, UidItem const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkVersionPatchManager::PatchInfo const *>(hkVersionPatchManager::PatchInfo const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<ClassVersion>(ClassVersion *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<UidItem>(UidItem *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value>(hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value>(hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value>(hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value *, int, hkTrait::TraitBool<1>);
template UidItem const * hkAddByteOffsetConst<UidItem>(UidItem const *, __int64);
template hkArray<hkVersionPatchManager::PatchInfo const *, hkContainerHeapAllocator>::hkArray();
template hkArray<ClassVersion, hkContainerHeapAllocator>::hkArray();
template hkArray<UidItem, hkContainerHeapAllocator>::hkArray();
template hkArray<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::hkArray();
template hkArray<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::hkArray();
template hkArray<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkVersionPatchManager::PatchInfo const *>::hkArrayBase();
template hkArrayBase<ClassVersion>::hkArrayBase();
template hkArrayBase<UidItem>::hkArrayBase();
template hkArrayBase<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value>::hkArrayBase();
template hkArrayBase<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value>::hkArrayBase();
template hkArrayBase<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value>::hkArrayBase();
template hkPointerMap<char const *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::hkSerializeMultiMap();
template hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::hkSerializeMultiMap();
template hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::hkSerializeMultiMap();
template hkSingleton<hkVersionPatchManager>::hkSingleton();
template hkStringMap<hkDataClassImpl *, hkContainerHeapAllocator>::hkStringMap();
template hkArray<hkVersionPatchManager::PatchInfo const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<ClassVersion, hkContainerHeapAllocator>::~hkArray();
template hkArray<UidItem, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkVersionPatchManager::PatchInfo const *>::~hkArrayBase();
template hkArrayBase<ClassVersion>::~hkArrayBase();
template hkArrayBase<UidItem>::~hkArrayBase();
template hkArrayBase<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value>::~hkArrayBase();
template hkArrayBase<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value>::~hkArrayBase();
template hkArrayBase<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value>::~hkArrayBase();
template hkPointerMap<char const *, int, hkContainerHeapAllocator>::~hkPointerMap();
template hkVersionPatchManager::PatchInfo const *& hkArrayBase<hkVersionPatchManager::PatchInfo const *>::operator[](int);
template hkVersionPatchManager::PatchInfo const *const & hkArrayBase<hkVersionPatchManager::PatchInfo const *>::operator[](int) const;
template ClassVersion & hkArrayBase<ClassVersion>::operator[](int);
template UidItem & hkArrayBase<UidItem>::operator[](int);
template UidItem const & hkArrayBase<UidItem>::operator[](int) const;
template hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value & hkArrayBase<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value>::operator[](int);
template hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value const & hkArrayBase<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value>::operator[](int) const;
template hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value & hkArrayBase<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value>::operator[](int);
template hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value const & hkArrayBase<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value>::operator[](int) const;
template hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value & hkArrayBase<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value>::operator[](int);
template hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value const & hkArrayBase<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value>::operator[](int) const;
template void hkArrayBase<hkVersionPatchManager::PatchInfo const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<ClassVersion>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<UidItem>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value>::_clearAndDeallocate(hkMemoryAllocator &);
template hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value & hkArrayBase<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value>::_expandOne(hkMemoryAllocator &);
template hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value & hkArrayBase<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value>::_expandOne(hkMemoryAllocator &);
template hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value & hkArrayBase<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<UidItem>::_insertAt(hkMemoryAllocator &, int, UidItem const &);
template void hkArrayBase<UidItem>::_insertAt(hkMemoryAllocator &, int, UidItem const *, int);
template void hkArrayBase<hkVersionPatchManager::PatchInfo const *>::_pushBack(hkMemoryAllocator &, hkVersionPatchManager::PatchInfo const *const &);
template void hkArrayBase<UidItem>::_pushBack(hkMemoryAllocator &, UidItem const &);
template hkResult hkArrayBase<hkVersionPatchManager::PatchInfo const *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<UidItem>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<ClassVersion>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkVersionPatchManager::PatchInfo const *>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<UidItem>::_spliceInto(hkMemoryAllocator &, int, int, UidItem const *, int);
template void hkArrayBase<hkVersionPatchManager::PatchInfo const *>::clear();
template void hkArrayBase<ClassVersion>::clear();
template void hkArrayBase<UidItem>::clear();
template void hkArrayBase<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value>::clear();
template void hkArrayBase<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value>::clear();
template void hkArrayBase<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value>::clear();
template void hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::clear();
template void hkArray<hkVersionPatchManager::PatchInfo const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<ClassVersion, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<UidItem, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::clearAndDeallocate();
template hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value & hkArray<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::expandOne();
template hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value & hkArray<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::expandOne();
template hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value & hkArray<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkVersionPatchManager::PatchInfo const *>::getCapacity() const;
template int hkArrayBase<ClassVersion>::getCapacity() const;
template int hkArrayBase<UidItem>::getCapacity() const;
template int hkArrayBase<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value>::getCapacity() const;
template int hkArrayBase<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value>::getCapacity() const;
template int hkArrayBase<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value>::getCapacity() const;
template int hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::getFirstIndex(int) const;
template int hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::getFirstIndex(char const *) const;
template int hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::getFirstIndex(unsigned __int64) const;
template int hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::getFreeIndex();
template int hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::getFreeIndex();
template int hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::getFreeIndex();
template Dummy * hkPointerMap<int, int, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkStringMap<hkDataClassImpl *, hkContainerHeapAllocator>::getIterator() const;
template int hkPointerMap<int, int, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkPointerMap<int, int, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkStringMap<hkDataClassImpl *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::getNextIndex(int) const;
template int hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::getNextIndex(int) const;
template int hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::getNextIndex(int) const;
template int hkStringMap<int, hkContainerHeapAllocator>::getOrInsert(char const *, int);
template int hkArrayBase<hkVersionPatchManager::PatchInfo const *>::getSize() const;
template int hkArrayBase<ClassVersion>::getSize() const;
template int hkArrayBase<UidItem>::getSize() const;
template int hkArrayBase<hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::Value>::getSize() const;
template int hkArrayBase<hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::Value>::getSize() const;
template int hkArrayBase<hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::Value>::getSize() const;
template int const & hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::getValue(int) const;
template int const & hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::getValue(int) const;
template int const & hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::getValue(int) const;
template hkDataClassImpl * hkStringMap<hkDataClassImpl *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template int hkPointerMap<char const *, int, hkContainerHeapAllocator>::getWithDefault(char const *, int) const;
template hkDataClassImpl * hkStringMap<hkDataClassImpl *, hkContainerHeapAllocator>::getWithDefault(char const *, hkDataClassImpl *) const;
template hkBool hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::hasKey(unsigned __int64) const;
template unsigned int hkPointerMap<char const *, int, hkContainerHeapAllocator>::insert(char const *, int);
template unsigned int hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator>>::insert(int, int const &);
template unsigned int hkSerializeMultiMap<char const *, int, hkPointerMap<char const *, int, hkContainerHeapAllocator>>::insert(char const *, int const &);
template unsigned int hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>>::insert(unsigned __int64, int const &);
template void hkStringMap<hkDataClassImpl *, hkContainerHeapAllocator>::insert(char const *, hkDataClassImpl *);
template hkBool hkPointerMap<int, int, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkStringMap<hkDataClassImpl *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkArray<hkVersionPatchManager::PatchInfo const *, hkContainerHeapAllocator>::pushBack(hkVersionPatchManager::PatchInfo const *const &);
template void hkArray<UidItem, hkContainerHeapAllocator>::pushBack(UidItem const &);
template void hkArrayBase<ClassVersion>::pushBackUnchecked(ClassVersion const &);
template hkResult hkStringMap<hkDataClassImpl *, hkContainerHeapAllocator>::remove(char const *);
template void hkArrayBase<hkVersionPatchManager::PatchInfo const *>::removeAt(int);
template void hkArrayBase<UidItem>::removeAtAndCopy(int);
template hkResult hkArray<ClassVersion, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArray<int, hkContainerHeapAllocator>::setSize(int, int const &);
template void hkArray<hkVersionPatchManager::PatchInfo const *, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkDataClass_MemberInfo, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkVersionPatchManager::PatchInfo const *, hkContainerHeapAllocator>::swap(hkArray<hkVersionPatchManager::PatchInfo const *, hkContainerHeapAllocator> &);
