// The inline functions and templates of headers that the original's compiler wrote out for hclBoneSpaceMeshMeshDeformPOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBoneSpaceMeshMeshDeformPOperator;

#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpoperator.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclBoneSpaceDeformer::LocalBlockP>(hclBoneSpaceDeformer::LocalBlockP *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclBoneSpaceDeformer::LocalBlockUnpackedP>(hclBoneSpaceDeformer::LocalBlockUnpackedP *, int, hkTrait::TraitBool<0>);
template hkArray<hclBoneSpaceDeformer::LocalBlockP, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockP>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedP>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclBoneSpaceDeformer::LocalBlockP, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockP>::~hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedP>::~hkArrayBase();
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockP>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedP>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockP>::clear();
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedP>::clear();
template void hkArray<hclBoneSpaceDeformer::LocalBlockP, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockP>::getCapacity() const;
template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedP>::getCapacity() const;
