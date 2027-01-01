// The inline functions and templates of headers that the original's compiler wrote out for hclClothSetupContainerReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclClothSetupContainer;

#include "havok/cloth/setup/container/hclclothsetupcontainer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::destruct<hkRefPtr<hclClothSetupObject>>(hkRefPtr<hclClothSetupObject> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hclNamedSetupMesh>>(hkRefPtr<hclNamedSetupMesh> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hclNamedTransformSetSetupObject>>(hkRefPtr<hclNamedTransformSetSetupObject> *, int, hkTrait::TraitBool<0>);
template hkArray<hkRefPtr<hclClothSetupObject>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hclNamedSetupMesh>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hclNamedTransformSetSetupObject>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hclClothSetupObject>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hclNamedSetupMesh>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hclNamedTransformSetSetupObject>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hclClothSetupObject>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hclNamedSetupMesh>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hclNamedTransformSetSetupObject>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRefPtr<hclClothSetupObject>>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hclNamedSetupMesh>>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hclNamedTransformSetSetupObject>>::~hkArrayBase();
template hkRefPtr<hclClothSetupObject>::~hkRefPtr();
template hkRefPtr<hclNamedSetupMesh>::~hkRefPtr();
template hkRefPtr<hclNamedTransformSetSetupObject>::~hkRefPtr();
template void hkRefPtr<hclClothSetupObject>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hclNamedSetupMesh>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hclNamedTransformSetSetupObject>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkRefPtr<hclClothSetupObject>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hclNamedSetupMesh>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hclNamedTransformSetSetupObject>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hclClothSetupObject>>::clear();
template void hkArrayBase<hkRefPtr<hclNamedSetupMesh>>::clear();
template void hkArrayBase<hkRefPtr<hclNamedTransformSetSetupObject>>::clear();
template void hkArray<hkRefPtr<hclClothSetupObject>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hclNamedSetupMesh>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hclNamedTransformSetSetupObject>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRefPtr<hclClothSetupObject>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hclNamedSetupMesh>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hclNamedTransformSetSetupObject>>::getCapacity() const;
