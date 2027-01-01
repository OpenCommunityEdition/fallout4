// The inline functions and templates of headers that the original's compiler wrote out for hclClothInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclClothInstance;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/cloth/cloth/transformset/hcltransformset.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithCopy<hclBuffer *>(hclBuffer **, int, hclBuffer *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hclSimClothInstance *>(hclSimClothInstance **, int, hclSimClothInstance *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hclTransformSet *>(hclTransformSet **, int, hclTransformSet *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclBuffer *>(hclBuffer **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclSimClothInstance *>(hclSimClothInstance **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclTransformSet *>(hclTransformSet **, int, hkTrait::TraitBool<1>);
template hkArray<hclBuffer *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclSimClothInstance *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclTransformSet *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBuffer *>::hkArrayBase();
template hkArrayBase<hclSimClothInstance *>::hkArrayBase();
template hkArrayBase<hclTransformSet *>::hkArrayBase();
template hkArray<hclBuffer *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclSimClothInstance *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclTransformSet *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclBuffer *>::~hkArrayBase();
template hkArrayBase<hclSimClothInstance *>::~hkArrayBase();
template hkArrayBase<hclTransformSet *>::~hkArrayBase();
template hclSimClothInstance *const & hkArrayBase<hclSimClothInstance *>::operator[](int) const;
template hclBufferDefinition const *const & hkArrayBase<hclBufferDefinition const *>::operator[](int) const;
template hclSimClothData const *const & hkArrayBase<hclSimClothData const *>::operator[](int) const;
template void hkArrayBase<hclBuffer *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclSimClothInstance *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclTransformSet *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclSimClothInstance *>::_pushBack(hkMemoryAllocator &, hclSimClothInstance *const &);
template hkResult hkArrayBase<hclBuffer *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclTransformSet *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclBuffer *>::_setSize(hkMemoryAllocator &, int, hclBuffer *const &);
template void hkArrayBase<hclTransformSet *>::_setSize(hkMemoryAllocator &, int, hclTransformSet *const &);
template void hkArrayBase<hclBuffer *>::clear();
template void hkArrayBase<hclSimClothInstance *>::clear();
template void hkArrayBase<hclTransformSet *>::clear();
template void hkArray<hclBuffer *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclSimClothInstance *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclTransformSet *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBuffer *>::getCapacity() const;
template int hkArrayBase<hclSimClothInstance *>::getCapacity() const;
template int hkArrayBase<hclTransformSet *>::getCapacity() const;
template int hkArrayBase<hclBuffer *>::getSize() const;
template int hkArrayBase<hclBufferDefinition const *>::getSize() const;
template void hkArray<hclSimClothInstance *, hkContainerHeapAllocator>::pushBack(hclSimClothInstance *const &);
template void hkArray<hclBuffer *, hkContainerHeapAllocator>::setSize(int, hclBuffer *const &);
template void hkArray<hclTransformSet *, hkContainerHeapAllocator>::setSize(int, hclTransformSet *const &);
