// The inline functions and templates of headers that the original's compiler wrote out for hclObjectSpaceMeshMeshDeformPNTBOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclObjectSpaceMeshMeshDeformPNTBOperator;

#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformpntboperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclObjectSpaceDeformer::LocalBlockPNTB>(hclObjectSpaceDeformer::LocalBlockPNTB *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>(hclObjectSpaceDeformer::LocalBlockUnpackedPNTB *, int, hkTrait::TraitBool<0>);
template hkArray<hclObjectSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::~hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::~hkArrayBase();
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::clear();
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::clear();
template void hkArray<hclObjectSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::getCapacity() const;
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::getCapacity() const;
