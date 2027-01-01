// The inline functions and templates of headers that the original's compiler wrote out for hkXmlTagfileWriter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDataClass;
struct __declspec(dllexport) hkDataObject_Handle;
class __declspec(dllexport) hkContentPredicate;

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
#include "havok/common/serialize/serialize/hkcontentpredicate.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilewriter.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilewriter.local.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/serialize/serialize/hkcontentpredicate.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkArrayUtil::construct<hkDataObject>(hkDataObject *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkDataClass>(hkDataClass *, int, hkDataClass const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDataClass>(hkDataClass *, int, hkTrait::TraitBool<0>);
template hkDataClass const * hkAddByteOffsetConst<hkDataClass>(hkDataClass const *, __int64);
template hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator>::hkArray();
template hkArray<hkDataClass, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkDataClass>::hkArrayBase();
template hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::hkMap(int);
template hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::hkMap(void *, int);
template hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::hkMap(hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::InternalInitializer);
template hkMapBase<hkDataObject_Handle, int, HandleOps>::hkMapBase(hkMapBase<hkDataObject_Handle, int, HandleOps>::InternalInitializer);
template hkMapBase<hkDataObject_Handle, int, HandleOps>::hkMapBase();
template hkArray<hkDataClass, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkDataClass>::~hkArrayBase();
template void * hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void * hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::operator new(unsigned __int64, void *);
template void * hkMapBase<hkDataObject_Handle, int, HandleOps>::operator new(unsigned __int64);
template void * hkMapBase<hkDataObject_Handle, int, HandleOps>::operator new(unsigned __int64, void *);
template void hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::operator delete(void *, void *);
template void hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkMapBase<hkDataObject_Handle, int, HandleOps>::operator delete(void *, void *);
template void hkMapBase<hkDataObject_Handle, int, HandleOps>::operator delete(void *, unsigned __int64);
template hkDataObject_Handle const & hkArrayBase<hkDataObject_Handle>::operator[](int) const;
template hkDataClass const & hkArrayBase<hkDataClass>::operator[](int) const;
template void * hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::operator new[](unsigned __int64, void *);
template void * hkMapBase<hkDataObject_Handle, int, HandleOps>::operator new[](unsigned __int64, void *);
template void hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::operator delete[](void *, void *);
template void hkMapBase<hkDataObject_Handle, int, HandleOps>::operator delete[](void *, void *);
template void hkArrayBase<hkDataClass>::_clearAndDeallocate(hkMemoryAllocator &);
template hkDataObject & hkArrayBase<hkDataObject>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkDataClass>::_pushBack(hkMemoryAllocator &, hkDataClass const &);
template hkResult hkArrayBase<hkDataClass_MemberInfo>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkDataClass_MemberInfo>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkDataClass>::clear();
template void hkArray<hkDataClass, hkContainerHeapAllocator>::clearAndDeallocate();
template unsigned short const * hkArrayBase<unsigned short>::end() const;
template hkDataObject & hkArray<hkDataObject, hkContainerHeapAllocator>::expandOne();
template Dummy * hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::findOrInsertKey(hkDataObject_Handle, int);
template int hkArrayBase<hkDataClass>::getCapacity() const;
template int hkMapBase<hkDataObject_Handle, int, HandleOps>::getCapacity() const;
template hkDataObject_Handle hkMapBase<hkDataObject_Handle, int, HandleOps>::getKey(Dummy *) const;
template void * hkMapBase<hkDataObject_Handle, int, HandleOps>::getMemStart() const;
template int hkArrayBase<hkDataClass>::getSize() const;
template int hkMapBase<hkDataObject_Handle, int, HandleOps>::getSize() const;
template int hkMapBase<hkDataObject_Handle, int, HandleOps>::getValue(Dummy *) const;
template hkBool hkMapBase<hkDataObject_Handle, int, HandleOps>::hasKey(hkDataObject_Handle) const;
template unsigned int hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::insert(hkDataObject_Handle, int);
template struct Emit<hkBool (hkTypeManager::Type::*)() const, &hkTypeManager::Type::isClassPointer>;
template unsigned int hkMapBase<hkDataObject_Handle, int, HandleOps>::isPower2(unsigned int);
template hkBool hkMapBase<hkDataObject_Handle, int, HandleOps>::isValid(Dummy *) const;
template void hkArray<char, hkContainerHeapAllocator>::pushBack(char const &);
template void hkArray<hkDataClass, hkContainerHeapAllocator>::pushBack(hkDataClass const &);
template void hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator>::setSize(int);
template void hkMapBase<hkDataObject_Handle, int, HandleOps>::setValue(Dummy *, int);
template unsigned int hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator>::tryInsert(hkDataObject_Handle, int, hkResult &);
template hkBool hkMapBase<hkDataObject_Handle, int, HandleOps>::wasReallocated() const;
