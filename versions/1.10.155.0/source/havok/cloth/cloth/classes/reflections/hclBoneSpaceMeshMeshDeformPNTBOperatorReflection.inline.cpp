// The inline functions and templates of headers that the original's compiler wrote out for hclBoneSpaceMeshMeshDeformPNTBOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBoneSpaceMeshMeshDeformPNTBOperator;

#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpntboperator.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclBoneSpaceDeformer::LocalBlockPNTB>(hclBoneSpaceDeformer::LocalBlockPNTB *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>(hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, int, hkTrait::TraitBool<0>);
template hkArray<hclBoneSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclBoneSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::~hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::~hkArrayBase();
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::clear();
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::clear();
template void hkArray<hclBoneSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::getCapacity() const;
template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::getCapacity() const;
