// The inline functions and templates of headers that the original's compiler wrote out for hclClothInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclClothInstance;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/transformset/hcltransformset.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithCopy<hclTransformSet *>(hclTransformSet **, int, hclTransformSet *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclTransformSet *>(hclTransformSet **, int, hkTrait::TraitBool<1>);
template hkArray<hclTransformSet *, hkContainerHeapAllocator>::hkArray<hclTransformSet *, hkContainerHeapAllocator>();
template hkArrayBase<hclTransformSet *>::hkArrayBase<hclTransformSet *>();
template hkArray<hclTransformSet *, hkContainerHeapAllocator>::~hkArray<hclTransformSet *, hkContainerHeapAllocator>();
template hkArrayBase<hclTransformSet *>::~hkArrayBase<hclTransformSet *>();
template hclBufferDefinition const *const & hkArrayBase<hclBufferDefinition const *>::operator[](int) const;
template void hkArrayBase<hclTransformSet *>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hclTransformSet *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclTransformSet *>::_setSize(hkMemoryAllocator &, int, hclTransformSet *const &);
template void hkArrayBase<hclTransformSet *>::clear();
template void hkArray<hclTransformSet *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclTransformSet *>::getCapacity() const;
template int hkArrayBase<hclBufferDefinition const *>::getSize() const;
template void hkArray<hclTransformSet *, hkContainerHeapAllocator>::setSize(int, hclTransformSet *const &);
