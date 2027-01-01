// The inline functions and templates of headers that the original's compiler wrote out for hclClothDataReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/cloth/cloth/transformset/hcltransformsetdefinition.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclBufferDefinition const *>(hclBufferDefinition const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclClothState const *>(hclClothState const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclOperator const *>(hclOperator const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclTransformSetDefinition const *>(hclTransformSetDefinition const **, int, hkTrait::TraitBool<1>);
template hkArray<hclAction const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclBufferDefinition const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclClothState const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclOperator const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclTransformSetDefinition const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclAction const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBufferDefinition const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclClothState const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclOperator const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclTransformSetDefinition const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclBufferDefinition const *, hkContainerHeapAllocator>::~hkArray<hclBufferDefinition const *, hkContainerHeapAllocator>();
template hkArray<hclClothState const *, hkContainerHeapAllocator>::~hkArray<hclClothState const *, hkContainerHeapAllocator>();
template hkArray<hclOperator const *, hkContainerHeapAllocator>::~hkArray<hclOperator const *, hkContainerHeapAllocator>();
template hkArray<hclTransformSetDefinition const *, hkContainerHeapAllocator>::~hkArray<hclTransformSetDefinition const *, hkContainerHeapAllocator>();
template hkArrayBase<hclBufferDefinition const *>::~hkArrayBase<hclBufferDefinition const *>();
template hkArrayBase<hclClothState const *>::~hkArrayBase<hclClothState const *>();
template hkArrayBase<hclOperator const *>::~hkArrayBase<hclOperator const *>();
template hkArrayBase<hclTransformSetDefinition const *>::~hkArrayBase<hclTransformSetDefinition const *>();
template void hkArrayBase<hclBufferDefinition const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclClothState const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclOperator const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclTransformSetDefinition const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBufferDefinition const *>::clear();
template void hkArrayBase<hclClothState const *>::clear();
template void hkArrayBase<hclOperator const *>::clear();
template void hkArrayBase<hclTransformSetDefinition const *>::clear();
template void hkArray<hclBufferDefinition const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclClothState const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclOperator const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclTransformSetDefinition const *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBufferDefinition const *>::getCapacity() const;
template int hkArrayBase<hclClothState const *>::getCapacity() const;
template int hkArrayBase<hclOperator const *>::getCapacity() const;
template int hkArrayBase<hclTransformSetDefinition const *>::getCapacity() const;
