// The inline functions and templates of headers that the original's compiler wrote out for hkBinaryTagfileReader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::construct<_hkDataObject_MemberHandle const *>(_hkDataObject_MemberHandle const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkDataClass::Cinfo::Member>(hkDataClass::Cinfo::Member *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<char *>(char **, int, char *const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkDataArray_Value>(hkDataArray_Value *, int, hkDataArray_Value const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkDataObject_Value>(hkDataObject_Value *, int, hkDataObject_Value const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<_hkDataObject_MemberHandle const *>(_hkDataObject_MemberHandle const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkDataArray_Value>(hkDataArray_Value *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDataObject_Value>(hkDataObject_Value *, int, hkTrait::TraitBool<0>);
template hkDataArray_Value const * hkAddByteOffsetConst<hkDataArray_Value>(hkDataArray_Value const *, __int64);
template hkDataObject_Value const * hkAddByteOffsetConst<hkDataObject_Value>(hkDataObject_Value const *, __int64);
template _hkDataObject_MemberHandle const ** hkAllocateStack<_hkDataObject_MemberHandle const *>(int, char const *);
template hkDataClass_MemberInfo * hkAllocateStack<hkDataClass_MemberInfo>(int, char const *);
template void hkDeallocateStack<_hkDataObject_MemberHandle const *>(_hkDataObject_MemberHandle const **, int);
template void hkDeallocateStack<hkDataClass_MemberInfo>(hkDataClass_MemberInfo *, int);
template hkArray<unsigned char, hkContainerTempAllocator>::hkArray<unsigned char, hkContainerTempAllocator>();
template hkArray<int, hkContainerTempAllocator>::hkArray<int, hkContainerTempAllocator>();
template hkArray<float, hkContainerTempAllocator>::hkArray<float, hkContainerTempAllocator>();
template hkArray<hkDataClassImpl *, hkContainerHeapAllocator>::hkArray<hkDataClassImpl *, hkContainerHeapAllocator>();
template hkArray<hkDataObjectImpl *, hkContainerHeapAllocator>::hkArray<hkDataObjectImpl *, hkContainerHeapAllocator>();
template hkArray<_hkDataObject_MemberHandle const *, hkContainerHeapAllocator>::hkArray<_hkDataObject_MemberHandle const *, hkContainerHeapAllocator>();
template hkArray<hkDataClass_MemberInfo, hkContainerHeapAllocator>::hkArray<hkDataClass_MemberInfo, hkContainerHeapAllocator>();
template hkArray<hkDataArray_Value, hkContainerHeapAllocator>::hkArray<hkDataArray_Value, hkContainerHeapAllocator>();
template hkArray<hkDataObject_Value, hkContainerHeapAllocator>::hkArray<hkDataObject_Value, hkContainerHeapAllocator>();
template hkArrayBase<_hkDataObject_MemberHandle const *>::hkArrayBase<_hkDataObject_MemberHandle const *>();
template hkArrayBase<hkDataArray_Value>::hkArrayBase<hkDataArray_Value>();
template hkArrayBase<hkDataObject_Value>::hkArrayBase<hkDataObject_Value>();
template hkLocalArray<_hkDataObject_MemberHandle const *>::hkLocalArray(int);
template hkLocalArray<hkDataClass_MemberInfo>::hkLocalArray(int);
template hkArray<unsigned char, hkContainerTempAllocator>::~hkArray<unsigned char, hkContainerTempAllocator>();
template hkArray<float, hkContainerTempAllocator>::~hkArray<float, hkContainerTempAllocator>();
template hkArray<hkDataClassImpl *, hkContainerHeapAllocator>::~hkArray<hkDataClassImpl *, hkContainerHeapAllocator>();
template hkArray<hkDataObjectImpl *, hkContainerHeapAllocator>::~hkArray<hkDataObjectImpl *, hkContainerHeapAllocator>();
template hkArray<_hkDataObject_MemberHandle const *, hkContainerHeapAllocator>::~hkArray<_hkDataObject_MemberHandle const *, hkContainerHeapAllocator>();
template hkArray<hkDataClass_MemberInfo, hkContainerHeapAllocator>::~hkArray<hkDataClass_MemberInfo, hkContainerHeapAllocator>();
template hkArray<hkDataArray_Value, hkContainerHeapAllocator>::~hkArray<hkDataArray_Value, hkContainerHeapAllocator>();
template hkArray<hkDataObject_Value, hkContainerHeapAllocator>::~hkArray<hkDataObject_Value, hkContainerHeapAllocator>();
template hkArrayBase<_hkDataObject_MemberHandle const *>::~hkArrayBase<_hkDataObject_MemberHandle const *>();
template hkArrayBase<hkDataArray_Value>::~hkArrayBase<hkDataArray_Value>();
template hkArrayBase<hkDataObject_Value>::~hkArrayBase<hkDataObject_Value>();
template hkLocalArray<_hkDataObject_MemberHandle const *>::~hkLocalArray<_hkDataObject_MemberHandle const *>();
template hkLocalArray<hkDataClass_MemberInfo>::~hkLocalArray<hkDataClass_MemberInfo>();
template hkBool hkEnum<hkDataWorld::DataWorldType, int>::operator==(hkDataWorld::DataWorldType) const;
template _hkDataObject_MemberHandle const *& hkArrayBase<_hkDataObject_MemberHandle const *>::operator[](int);
template hkDataClass::Cinfo::Member & hkArrayBase<hkDataClass::Cinfo::Member>::operator[](int);
template hkDataArray_Value & hkArrayBase<hkDataArray_Value>::operator[](int);
template hkDataObject_Value & hkArrayBase<hkDataObject_Value>::operator[](int);
template void hkArrayBase<char *>::_append(hkMemoryAllocator &, char *const *, int);
template void hkArrayBase<_hkDataObject_MemberHandle const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDataArray_Value>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDataObject_Value>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDataArray_Value>::_pushBack(hkMemoryAllocator &, hkDataArray_Value const &);
template void hkArrayBase<hkDataObject_Value>::_pushBack(hkMemoryAllocator &, hkDataObject_Value const &);
template void hkArrayBase<float>::_setDataUnchecked(float *, int, int);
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
template hkBool hkLocalArray<_hkDataObject_MemberHandle const *>::wasReallocated() const;
template hkBool hkLocalArray<hkDataClass_MemberInfo>::wasReallocated() const;
