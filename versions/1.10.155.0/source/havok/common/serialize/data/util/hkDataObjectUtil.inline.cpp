// The inline functions and templates of headers that the original's compiler wrote out for hkDataObjectUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDataObjectToNative;
class __declspec(dllexport) hkObjectResource;
class __declspec(dllexport) hkPackfileData;
struct __declspec(dllexport) hkDataObject_Handle;
class __declspec(dllexport) hkDataObject;
class __declspec(dllexport) hkDataObject_Value;
class __declspec(dllexport) hkTypeManager;
class __declspec(dllexport) hkDataArray;
class __declspec(dllexport) hkDataClass;
class __declspec(dllexport) hkReferencedObject;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/memoryclasses/hkmemoryclasses.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/data/util/hkdataobjecttonative.h"
#include "havok/common/serialize/data/util/hkdataobjectutil.local.h"
#include "havok/common/serialize/packfile/hkpackfiledata.h"
#include "havok/common/serialize/resource/hkobjectresource.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/common/serialize/util/hkserializemultimap.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/base/reflection/registry/hktypeinforegistry.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/packfile/hkpackfiledata.h"
#include "havok/source/common/serialize/resource/hkobjectresource.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template unsigned __int64 hkPointerMap<void *, char const *, hkContainerHeapAllocator>::StoreCast<void *>(void *);
template unsigned __int64 hkPointerMap<void *, char const *, hkContainerHeapAllocator>::StoreCast<char const *>(char const *);
template void hkArrayUtil::construct<hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value>(hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkPackfileData::Chunk>(hkPackfileData::Chunk *, int, hkPackfileData::Chunk const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkDataObject_Handle>(hkDataObject_Handle *, int, hkDataObject_Handle const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDataObjectToNative::Alloc>(hkDataObjectToNative::Alloc *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkPackfileData::Chunk>(hkPackfileData::Chunk *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDataObjectToNative::PointerInfo>(hkDataObjectToNative::PointerInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value>(hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDataObject_Handle>(hkDataObject_Handle *, int, hkTrait::TraitBool<0>);
template hkPackfileData::Chunk const * hkAddByteOffsetConst<hkPackfileData::Chunk>(hkPackfileData::Chunk const *, __int64);
template hkDataObject_Handle const * hkAddByteOffsetConst<hkDataObject_Handle>(hkDataObject_Handle const *, __int64);
template hkArray<hkDataObjectToNative::Alloc, hkContainerTempAllocator>::hkArray();
template hkArray<hkDataObjectToNative::PointerInfo, hkContainerTempAllocator>::hkArray();
template hkArray<hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::hkArray();
template hkArray<hkDataObject_Handle, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkDataObjectToNative::Alloc>::hkArrayBase();
template hkArrayBase<hkDataObjectToNative::PointerInfo>::hkArrayBase();
template hkArrayBase<hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value>::hkArrayBase();
template hkArrayBase<hkDataObject_Handle>::hkArrayBase();
template hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::hkMap(int);
template hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::hkMap(int);
template hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::hkMap(void *, int);
template hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::hkMap(hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::InternalInitializer);
template hkMap<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::hkMap(int);
template hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::hkMapBase();
template hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::hkMapBase(hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::InternalInitializer);
template hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::hkMapBase();
template hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>>::hkMapBase();
template hkRefPtr<hkClassNameRegistry const>::hkRefPtr(hkClassNameRegistry const *);
template hkRefPtr<hkPackfileData>::hkRefPtr();
template hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::hkSerializeMultiMap();
template hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value::Value();
template hkArray<hkDataObjectToNative::Alloc, hkContainerTempAllocator>::~hkArray();
template hkArray<hkDataObjectToNative::PointerInfo, hkContainerTempAllocator>::~hkArray();
template hkArray<hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkDataObject_Handle, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkDataObjectToNative::Alloc>::~hkArrayBase();
template hkArrayBase<hkDataObjectToNative::PointerInfo>::~hkArrayBase();
template hkArrayBase<hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value>::~hkArrayBase();
template hkArrayBase<hkDataObject_Handle>::~hkArrayBase();
template hkRefPtr<hkPackfileData>::~hkRefPtr();
template void * hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void * hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::operator new(unsigned __int64, void *);
template void * hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::operator new(unsigned __int64);
template void * hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::operator new(unsigned __int64, void *);
template void hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::operator delete(void *, void *);
template void hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::operator delete(void *, void *);
template void hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkPackfileData>::operator=(hkPackfileData *);
template hkDataObjectToNative::Alloc & hkArrayBase<hkDataObjectToNative::Alloc>::operator[](int);
template hkDataObjectToNative::Alloc const & hkArrayBase<hkDataObjectToNative::Alloc>::operator[](int) const;
template hkDataObjectToNative::PointerInfo const & hkArrayBase<hkDataObjectToNative::PointerInfo>::operator[](int) const;
template hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value & hkArrayBase<hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value>::operator[](int);
template hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value const & hkArrayBase<hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkPackfileData>, hkPackfileData *>;
template hkPackfileData * hkRefPtr<hkPackfileData>::operator->() const;
template void * hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::operator new[](unsigned __int64, void *);
template void * hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::operator new[](unsigned __int64, void *);
template void hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::operator delete[](void *, void *);
template void hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::operator delete[](void *, void *);
template unsigned __int64 hkPointerMapCast<void *, unsigned __int64>::StoreCast(void *);
template void hkArrayBase<hkDataObjectToNative::Alloc>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDataObjectToNative::PointerInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDataObject_Handle>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkPackfileData::Chunk>::_pushBack(hkMemoryAllocator &, hkPackfileData::Chunk const &);
template void hkArrayBase<hkDataObject_Handle>::_pushBack(hkMemoryAllocator &, hkDataObject_Handle const &);
template hkResult hkArrayBase<hkDataObjectToNative::PointerInfo>::_reserve(hkMemoryAllocator &, int);
template hkDataObject_Handle & hkArrayBase<hkDataObject_Handle>::back();
template hkVariant * hkArrayBase<hkVariant>::begin();
template void hkArrayBase<hkDataObjectToNative::Alloc>::clear();
template void hkArrayBase<hkPackfileData::Chunk>::clear();
template void hkArrayBase<hkDataObjectToNative::PointerInfo>::clear();
template void hkArrayBase<hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value>::clear();
template void hkArrayBase<hkDataObject_Handle>::clear();
template void hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::clear();
template void hkArray<hkDataObjectToNative::Alloc, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkDataObjectToNative::PointerInfo, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkDataObject_Handle, hkContainerHeapAllocator>::clearAndDeallocate();
template hkVariant * hkArrayBase<hkVariant>::end();
template struct Emit<unsigned int (*)(const hkDataObject_Handle &, const hkDataObject_Handle &), &hkMapOperations<hkDataObject_Handle>::equal>;
template Dummy * hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::findOrInsertKey(hkDataObject_Handle, hkDataObject_Handle);
template int hkArrayBase<hkDataObjectToNative::Alloc>::getCapacity() const;
template int hkArrayBase<hkPackfileData::Chunk>::getCapacity() const;
template int hkArrayBase<hkDataObjectToNative::PointerInfo>::getCapacity() const;
template int hkArrayBase<hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value>::getCapacity() const;
template int hkArrayBase<hkDataObject_Handle>::getCapacity() const;
template int hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::getCapacity() const;
template int hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::getFirstIndex(hkDataObject_Handle) const;
template Dummy * hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::getIterator() const;
template Dummy * hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>>::getIterator() const;
template hkDataObject_Handle hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::getKey(Dummy *) const;
template void * hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::getMemStart() const;
template Dummy * hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::getNext(Dummy *) const;
template Dummy * hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>>::getNext(Dummy *) const;
template int hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::getNextIndex(int) const;
template int hkArrayBase<hkDataObjectToNative::Alloc>::getSize() const;
template int hkArrayBase<hkDataObjectToNative::PointerInfo>::getSize() const;
template int hkArrayBase<hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::Value>::getSize() const;
template int hkArrayBase<hkDataObject_Handle>::getSize() const;
template int hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::getSize() const;
template int hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>>::getValue(Dummy *) const;
template hkDataObject_Handle hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::getValue(Dummy *) const;
template Copier::LiveObjectInfo hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>>::getValue(Dummy *) const;
template Copier::PointerPatch const & hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::getValue(int) const;
template hkBool hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::hasKey(hkDataObject_Handle) const;
template struct Emit<unsigned int (*)(const hkDataObject_Handle &, unsigned int), &hkMapOperations<hkDataObject_Handle>::hash>;
template int hkArrayBase<hkDataObject_Handle>::indexOf(hkDataObject_Handle const &, int, int) const;
template unsigned int hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::insert(hkDataObject_Handle, int);
template unsigned int hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::insert(hkDataObject_Handle, hkDataObject_Handle);
template unsigned int hkMap<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::insert(hkDataObject_Handle, Copier::LiveObjectInfo);
template unsigned int hkPointerMap<void *, char const *, hkContainerHeapAllocator>::insert(void *, char const *);
template unsigned int hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::insert(hkDataObject_Handle, Copier::PointerPatch const &);
template struct Emit<void (*)(hkDataObject_Handle &), &hkMapOperations<hkDataObject_Handle>::invalidate>;
template unsigned int hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::isPower2(unsigned int);
template hkBool hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::isValid(Dummy *) const;
template hkBool hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>>::isValid(Dummy *) const;
template struct Emit<unsigned int (*)(hkDataObject_Handle &), &hkMapOperations<hkDataObject_Handle>::isValid>;
template void hkArrayBase<hkDataObject_Handle>::popBack(int);
template void hkArray<void *, hkContainerHeapAllocator>::pushBack(void *const &);
template void hkArray<hkPackfileData::Chunk, hkContainerHeapAllocator>::pushBack(hkPackfileData::Chunk const &);
template void hkArray<hkDataObject_Handle, hkContainerHeapAllocator>::pushBack(hkDataObject_Handle const &);
template void hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>>::removeKey(hkDataObject_Handle);
template hkResult hkArray<hkDataObjectToNative::PointerInfo, hkContainerTempAllocator>::reserve(int);
template void hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::reserve(int);
template void hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::reserve(int);
template void hkMap<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::reserve(int);
template void hkRefPtr<hkPackfileData>::setAndDontIncrementRefCount(hkPackfileData *);
template void hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::setValue(Dummy *, hkDataObject_Handle);
template void hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>>::setValue(Dummy *, Copier::LiveObjectInfo);
template unsigned int hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::tryInsert(hkDataObject_Handle, hkDataObject_Handle, hkResult &);
template hkPackfileData * hkRefPtr<hkPackfileData>::val() const;
template hkBool hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>>::wasReallocated() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, void * a0, int a1, HK_MEMORY_CLASS a2) { ::new (p) hkPackfileData::Chunk(a0, a1, a2); }
#pragma inline_depth()
