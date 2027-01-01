// The inline functions and templates of headers that the original's compiler wrote out for hclBoneSpaceMeshMeshDeformPNOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBoneSpaceDeformer;
class __declspec(dllexport) hclBoneSpaceMeshMeshDeformPNOperator;
class __declspec(dllexport) hclBoneSpaceMeshMeshDeformOperator;

#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformoperator.h"
#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpnoperator.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hclBoneSpaceDeformer::FourBlendEntryBlock>(hclBoneSpaceDeformer::FourBlendEntryBlock *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclBoneSpaceDeformer::LocalBlockPN>(hclBoneSpaceDeformer::LocalBlockPN *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclBoneSpaceDeformer::LocalBlockUnpackedPN>(hclBoneSpaceDeformer::LocalBlockUnpackedPN *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclBoneSpaceDeformer::OneBlendEntryBlock>(hclBoneSpaceDeformer::OneBlendEntryBlock *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclBoneSpaceDeformer::ThreeBlendEntryBlock>(hclBoneSpaceDeformer::ThreeBlendEntryBlock *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclBoneSpaceDeformer::TwoBlendEntryBlock>(hclBoneSpaceDeformer::TwoBlendEntryBlock *, int, hkTrait::TraitBool<0>);
template hkArray<hclBoneSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclBoneSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclBoneSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclBoneSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBoneSpaceDeformer::FourBlendEntryBlock>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPN>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBoneSpaceDeformer::OneBlendEntryBlock>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBoneSpaceDeformer::ThreeBlendEntryBlock>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBoneSpaceDeformer::TwoBlendEntryBlock>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hclBoneSpaceMeshMeshDeformOperator::ScaleNormalBehaviour, unsigned int>::hkEnum();
template hkArray<hclBoneSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclBoneSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclBoneSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclBoneSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclBoneSpaceDeformer::FourBlendEntryBlock>::~hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::~hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPN>::~hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::OneBlendEntryBlock>::~hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::ThreeBlendEntryBlock>::~hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::TwoBlendEntryBlock>::~hkArrayBase();
template void hkArrayBase<hclBoneSpaceDeformer::FourBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPN>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBoneSpaceDeformer::OneBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBoneSpaceDeformer::ThreeBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBoneSpaceDeformer::TwoBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBoneSpaceDeformer::FourBlendEntryBlock>::clear();
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::clear();
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPN>::clear();
template void hkArrayBase<hclBoneSpaceDeformer::OneBlendEntryBlock>::clear();
template void hkArrayBase<hclBoneSpaceDeformer::ThreeBlendEntryBlock>::clear();
template void hkArrayBase<hclBoneSpaceDeformer::TwoBlendEntryBlock>::clear();
template void hkArray<hclBoneSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclBoneSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclBoneSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclBoneSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBoneSpaceDeformer::FourBlendEntryBlock>::getCapacity() const;
template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::getCapacity() const;
template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPN>::getCapacity() const;
template int hkArrayBase<hclBoneSpaceDeformer::OneBlendEntryBlock>::getCapacity() const;
template int hkArrayBase<hclBoneSpaceDeformer::ThreeBlendEntryBlock>::getCapacity() const;
template int hkArrayBase<hclBoneSpaceDeformer::TwoBlendEntryBlock>::getCapacity() const;
