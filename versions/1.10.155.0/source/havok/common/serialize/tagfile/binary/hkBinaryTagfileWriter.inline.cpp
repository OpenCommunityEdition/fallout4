// The inline functions and templates of headers that the original's compiler wrote out for hkBinaryTagfileWriter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDataObject;
class __declspec(dllexport) hkDataArray;
class __declspec(dllexport) hkDataArray_Value;
class __declspec(dllexport) hkDataObject_Value;
class __declspec(dllexport) hkDataClass;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<hkDataObject *>(hkDataObject **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkDataObject *>(hkDataObject **, int, hkTrait::TraitBool<1>);
template hkArray<unsigned char, hkContainerTempAllocator>::hkArray(unsigned char *, int, int);
template hkArray<hkDataObject *, hkContainerTempAllocator>::hkArray();
template hkArrayBase<hkDataObject *>::hkArrayBase();
template hkArray<hkDataObject *, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<hkDataObject *>::~hkArrayBase();
template hkDataObject *& hkArrayBase<hkDataObject *>::operator[](int);
template void hkArrayBase<hkDataObject *>::_clearAndDeallocate(hkMemoryAllocator &);
template hkDataObject *& hkArrayBase<hkDataObject *>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkDataObject *>::clear();
template void hkArray<hkDataObject *, hkContainerTempAllocator>::clearAndDeallocate();
template unsigned char * hkArray<unsigned char, hkContainerTempAllocator>::expandBy(int);
template hkDataObject *& hkArray<hkDataObject *, hkContainerTempAllocator>::expandOne();
template int hkArrayBase<hkDataObject *>::getCapacity() const;
template int hkArrayBase<hkDataObject *>::getSize() const;
template void hkArray<unsigned char, hkContainerTempAllocator>::setSize(int, unsigned char const &);
