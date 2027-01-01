// The inline functions and templates of headers that the original's compiler wrote out for hclClothSetupObjectReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclClothSetupObject;

#include "havok/cloth/setup/cloth/hclclothsetupobject.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclBufferSetupObject const *>(hclBufferSetupObject const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclClothStateSetupObject const *>(hclClothStateSetupObject const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclOperatorSetupObject const *>(hclOperatorSetupObject const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclSimClothSetupObject const *>(hclSimClothSetupObject const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclTransformSetSetupObject const *>(hclTransformSetSetupObject const **, int, hkTrait::TraitBool<1>);
template hkArray<hclBufferSetupObject const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclClothStateSetupObject const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclOperatorSetupObject const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclSimClothSetupObject const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclTransformSetSetupObject const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBufferSetupObject const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclClothStateSetupObject const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclOperatorSetupObject const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclSimClothSetupObject const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclTransformSetSetupObject const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclBufferSetupObject const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclClothStateSetupObject const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclOperatorSetupObject const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclSimClothSetupObject const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclTransformSetSetupObject const *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclBufferSetupObject const *>::~hkArrayBase();
template hkArrayBase<hclClothStateSetupObject const *>::~hkArrayBase();
template hkArrayBase<hclOperatorSetupObject const *>::~hkArrayBase();
template hkArrayBase<hclSimClothSetupObject const *>::~hkArrayBase();
template hkArrayBase<hclTransformSetSetupObject const *>::~hkArrayBase();
template void hkArrayBase<hclBufferSetupObject const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclClothStateSetupObject const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclOperatorSetupObject const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclSimClothSetupObject const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclTransformSetSetupObject const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBufferSetupObject const *>::clear();
template void hkArrayBase<hclClothStateSetupObject const *>::clear();
template void hkArrayBase<hclOperatorSetupObject const *>::clear();
template void hkArrayBase<hclSimClothSetupObject const *>::clear();
template void hkArrayBase<hclTransformSetSetupObject const *>::clear();
template void hkArray<hclBufferSetupObject const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclClothStateSetupObject const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclOperatorSetupObject const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclSimClothSetupObject const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclTransformSetSetupObject const *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBufferSetupObject const *>::getCapacity() const;
template int hkArrayBase<hclClothStateSetupObject const *>::getCapacity() const;
template int hkArrayBase<hclOperatorSetupObject const *>::getCapacity() const;
template int hkArrayBase<hclSimClothSetupObject const *>::getCapacity() const;
template int hkArrayBase<hclTransformSetSetupObject const *>::getCapacity() const;
