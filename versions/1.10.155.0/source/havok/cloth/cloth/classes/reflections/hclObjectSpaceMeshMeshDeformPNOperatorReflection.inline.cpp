// The inline functions and templates of headers that the original's compiler wrote out for hclObjectSpaceMeshMeshDeformPNOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclObjectSpaceDeformer;
class __declspec(dllexport) hclObjectSpaceMeshMeshDeformPNOperator;
class __declspec(dllexport) hclObjectSpaceMeshMeshDeformOperator;

#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformoperator.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformpnoperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hclObjectSpaceDeformer::FourBlendEntryBlock>(hclObjectSpaceDeformer::FourBlendEntryBlock *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::LocalBlockPN>(hclObjectSpaceDeformer::LocalBlockPN *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::LocalBlockUnpackedPN>(hclObjectSpaceDeformer::LocalBlockUnpackedPN *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::OneBlendEntryBlock>(hclObjectSpaceDeformer::OneBlendEntryBlock *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::ThreeBlendEntryBlock>(hclObjectSpaceDeformer::ThreeBlendEntryBlock *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::TwoBlendEntryBlock>(hclObjectSpaceDeformer::TwoBlendEntryBlock *, int, hkTrait::TraitBool<0>);
template hkArray<hclObjectSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockPN>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPN>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hclObjectSpaceMeshMeshDeformOperator::ScaleNormalBehaviour, unsigned int>::hkEnum();
template hkArray<hclObjectSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclObjectSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclObjectSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclObjectSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclObjectSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::~hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockPN>::~hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPN>::~hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::~hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::~hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::~hkArrayBase();
template void hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockPN>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPN>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::clear();
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockPN>::clear();
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPN>::clear();
template void hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::clear();
template void hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::clear();
template void hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::clear();
template void hkArray<hclObjectSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclObjectSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclObjectSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclObjectSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclObjectSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::getCapacity() const;
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockPN>::getCapacity() const;
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPN>::getCapacity() const;
template int hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::getCapacity() const;
template int hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::getCapacity() const;
template int hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::getCapacity() const;
