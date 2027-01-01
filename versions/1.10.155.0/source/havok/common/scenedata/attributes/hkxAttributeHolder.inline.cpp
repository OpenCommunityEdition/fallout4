// The inline functions and templates of headers that the original's compiler wrote out for hkxAttributeHolder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/scenedata/attributes/hkxattributegroup.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/attributes/hkxattribute.h"
#include "havok/source/common/scenedata/attributes/hkxattributegroup.h"

template hkArray<hkxAttribute, hkContainerHeapAllocator>::hkArray();
template hkArray<hkxAttributeGroup, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkxAttribute>::hkArrayBase();
template hkArrayBase<hkxAttributeGroup>::hkArrayBase();
template hkxAttributeGroup const & hkArrayBase<hkxAttributeGroup>::operator[](int) const;
template hkResult hkArrayBase<hkxAttributeGroup>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkxAttributeGroup>::copy(hkxAttributeGroup *, hkxAttributeGroup const *, int);
template int hkArrayBase<hkxAttributeGroup>::getSize() const;
