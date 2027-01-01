// The inline functions and templates of headers that the original's compiler wrote out for hkXmlTagfileWriter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDataClass;
struct __declspec(dllexport) hkDataObject_Handle;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<hkDataObject>(hkDataObject *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkDataClass>(hkDataClass *, int, hkDataClass const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDataClass>(hkDataClass *, int, hkTrait::TraitBool<0>);
template hkDataClass const * hkAddByteOffsetConst<hkDataClass>(hkDataClass const *, __int64);
template hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator>::hkArray();
template hkArray<hkDataClass, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkDataClass>::hkArrayBase();
template hkArray<hkDataClass, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkDataClass>::~hkArrayBase();
template hkDataObject_Handle const & hkArrayBase<hkDataObject_Handle>::operator[](int) const;
template hkDataClass const & hkArrayBase<hkDataClass>::operator[](int) const;
template void hkArrayBase<hkDataClass>::_clearAndDeallocate(hkMemoryAllocator &);
template hkDataObject & hkArrayBase<hkDataObject>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkDataClass>::_pushBack(hkMemoryAllocator &, hkDataClass const &);
template hkResult hkArrayBase<hkDataClass_MemberInfo>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkDataClass_MemberInfo>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkDataClass>::clear();
template void hkArray<hkDataClass, hkContainerHeapAllocator>::clearAndDeallocate();
template unsigned short const * hkArrayBase<unsigned short>::end() const;
template hkDataObject & hkArray<hkDataObject, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkDataClass>::getCapacity() const;
template int hkArrayBase<hkDataClass>::getSize() const;
template void hkArray<char, hkContainerHeapAllocator>::pushBack(char const &);
template void hkArray<hkDataClass, hkContainerHeapAllocator>::pushBack(hkDataClass const &);
template void hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator>::setSize(int);
