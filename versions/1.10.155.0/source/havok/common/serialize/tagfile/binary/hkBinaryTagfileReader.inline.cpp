// The inline functions and templates of headers that the original's compiler wrote out for hkBinaryTagfileReader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDataArray_Value;
class __declspec(dllexport) hkBinaryTagfileReader;
class __declspec(dllexport) hkDataObject_Value;
class __declspec(dllexport) hkDataArray;
class __declspec(dllexport) hkDataObject;
class __declspec(dllexport) hkDataClass;
class __declspec(dllexport) hkIArchive;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/iarchive/hkiarchive.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/tagfile/binary/hkbinarytagfilereader.h"
#include "havok/common/serialize/tagfile/binary/hkbinarytagfilereader.local.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkDataArray_Value const * hkAddByteOffsetConst<hkDataArray_Value>(hkDataArray_Value const *, __int64);
template hkDataObject_Value const * hkAddByteOffsetConst<hkDataObject_Value>(hkDataObject_Value const *, __int64);
template void hkDeallocateStack<_hkDataObject_MemberHandle const *>(_hkDataObject_MemberHandle const **, int);
template void hkDeallocateStack<hkDataClass_MemberInfo>(hkDataClass_MemberInfo *, int);
template hkArray<unsigned char, hkContainerTempAllocator>::hkArray(int);
template hkArray<unsigned char, hkContainerTempAllocator>::hkArray();
template hkArray<int, hkContainerTempAllocator>::hkArray();
template hkArray<float, hkContainerTempAllocator>::hkArray(int);
template hkArray<float, hkContainerTempAllocator>::hkArray();
template hkArray<hkDataClassImpl *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkDataObjectImpl *, hkContainerHeapAllocator>::hkArray();
template hkArray<_hkDataObject_MemberHandle const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkDataClass_MemberInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkDataArray_Value, hkContainerHeapAllocator>::hkArray();
template hkArray<hkDataObject_Value, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<_hkDataObject_MemberHandle const *>::hkArrayBase();
template hkArrayBase<hkDataArray_Value>::hkArrayBase();
template hkArrayBase<hkDataObject_Value>::hkArrayBase();
template hkLocalArray<_hkDataObject_MemberHandle const *>::hkLocalArray(int);
template hkLocalArray<hkDataClass_MemberInfo>::hkLocalArray(int);
template hkArray<unsigned char, hkContainerTempAllocator>::~hkArray();
template hkArray<float, hkContainerTempAllocator>::~hkArray();
template hkArray<hkDataClassImpl *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkDataObjectImpl *, hkContainerHeapAllocator>::~hkArray();
template hkArray<_hkDataObject_MemberHandle const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkDataClass_MemberInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkDataArray_Value, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkDataObject_Value, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<_hkDataObject_MemberHandle const *>::~hkArrayBase();
template hkArrayBase<hkDataArray_Value>::~hkArrayBase();
template hkArrayBase<hkDataObject_Value>::~hkArrayBase();
template hkLocalArray<_hkDataObject_MemberHandle const *>::~hkLocalArray();
template hkLocalArray<hkDataClass_MemberInfo>::~hkLocalArray();
template hkBool hkEnum<hkDataWorld::DataWorldType, int>::operator==(hkDataWorld::DataWorldType) const;
template _hkDataObject_MemberHandle const *& hkArrayBase<_hkDataObject_MemberHandle const *>::operator[](int);
template hkDataClass::Cinfo::Member & hkArrayBase<hkDataClass::Cinfo::Member>::operator[](int);
template hkDataArray_Value & hkArrayBase<hkDataArray_Value>::operator[](int);
template hkDataObject_Value & hkArrayBase<hkDataObject_Value>::operator[](int);
template void hkArrayBase<_hkDataObject_MemberHandle const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDataArray_Value>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDataObject_Value>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDataArray_Value>::_pushBack(hkMemoryAllocator &, hkDataArray_Value const &);
template void hkArrayBase<hkDataObject_Value>::_pushBack(hkMemoryAllocator &, hkDataObject_Value const &);
template void hkArrayBase<hkDataClass::Cinfo::Member>::_setSize(hkMemoryAllocator &, int);
template void hkArray<char *, hkContainerHeapAllocator>::append(char *const *, int);
template void hkArrayBase<_hkDataObject_MemberHandle const *>::clear();
template void hkArrayBase<hkDataArray_Value>::clear();
template void hkArrayBase<hkDataObject_Value>::clear();
template void hkArray<unsigned char, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<float, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkDataClassImpl *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkDataObjectImpl *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<_hkDataObject_MemberHandle const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkDataClass_MemberInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkDataArray_Value, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkDataObject_Value, hkContainerHeapAllocator>::clearAndDeallocate();
template unsigned char * hkArrayBase<unsigned char>::end();
template int hkArrayBase<_hkDataObject_MemberHandle const *>::getCapacity() const;
template int hkArrayBase<hkDataArray_Value>::getCapacity() const;
template int hkArrayBase<hkDataObject_Value>::getCapacity() const;
template int hkArrayBase<hkDataArray_Value>::getSize() const;
template int hkArrayBase<hkDataObject_Value>::getSize() const;
template struct Emit<hkBool (hkTypeManager::Type::*)() const, &hkTypeManager::Type::isVec>;
template void hkArray<hkDataClassImpl *, hkContainerHeapAllocator>::pushBack(hkDataClassImpl *const &);
template void hkArray<hkDataObjectImpl *, hkContainerHeapAllocator>::pushBack(hkDataObjectImpl *const &);
template void hkArray<hkDataArray_Value, hkContainerHeapAllocator>::pushBack(hkDataArray_Value const &);
template void hkArray<hkDataObject_Value, hkContainerHeapAllocator>::pushBack(hkDataObject_Value const &);
template hkResult hkArray<unsigned char, hkContainerTempAllocator>::reserve(int);
template void hkArray<unsigned char, hkContainerTempAllocator>::setSize(int);
template void hkArray<float, hkContainerTempAllocator>::setSize(int);
template void hkArray<hkDataClass::Cinfo::Member, hkContainerHeapAllocator>::setSize(int);
template void hkArrayBase<unsigned char>::setSizeUnchecked(int);
template void hkArrayBase<_hkDataObject_MemberHandle const *>::setSizeUnchecked(int);
template void hkArrayBase<hkDataClass_MemberInfo>::setSizeUnchecked(int);
template hkBool hkLocalArray<_hkDataObject_MemberHandle const *>::wasReallocated() const;
template hkBool hkLocalArray<hkDataClass_MemberInfo>::wasReallocated() const;
