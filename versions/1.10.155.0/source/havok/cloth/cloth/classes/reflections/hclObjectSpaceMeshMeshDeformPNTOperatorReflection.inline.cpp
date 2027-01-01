// The inline functions and templates of headers that the original's compiler wrote out for hclObjectSpaceMeshMeshDeformPNTOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclObjectSpaceMeshMeshDeformPNTOperator;

#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformpntoperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclObjectSpaceDeformer::LocalBlockPNT>(hclObjectSpaceDeformer::LocalBlockPNT *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>(hclObjectSpaceDeformer::LocalBlockUnpackedPNT *, int, hkTrait::TraitBool<0>);
template hkArray<hclObjectSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNT>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNT>::~hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>::~hkArrayBase();
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNT>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNT>::clear();
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>::clear();
template void hkArray<hclObjectSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNT>::getCapacity() const;
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>::getCapacity() const;
