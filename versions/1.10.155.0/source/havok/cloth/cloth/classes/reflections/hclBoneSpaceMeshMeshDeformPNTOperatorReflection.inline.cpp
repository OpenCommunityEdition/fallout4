// The inline functions and templates of headers that the original's compiler wrote out for hclBoneSpaceMeshMeshDeformPNTOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBoneSpaceMeshMeshDeformPNTOperator;

#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpntoperator.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclBoneSpaceDeformer::LocalBlockPNT>(hclBoneSpaceDeformer::LocalBlockPNT *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>(hclBoneSpaceDeformer::LocalBlockUnpackedPNT *, int, hkTrait::TraitBool<0>);
template hkArray<hclBoneSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNT>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclBoneSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNT>::~hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>::~hkArrayBase();
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNT>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNT>::clear();
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>::clear();
template void hkArray<hclBoneSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNT>::getCapacity() const;
template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>::getCapacity() const;
