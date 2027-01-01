// The inline functions and templates of headers that the original's compiler wrote out for hclObjectSpaceMeshMeshDeformPOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclObjectSpaceMeshMeshDeformPOperator;

#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformpoperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclObjectSpaceDeformer::LocalBlockP>(hclObjectSpaceDeformer::LocalBlockP *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::LocalBlockUnpackedP>(hclObjectSpaceDeformer::LocalBlockUnpackedP *, int, hkTrait::TraitBool<0>);
template hkArray<hclObjectSpaceDeformer::LocalBlockP, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::LocalBlockP, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::~hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::~hkArrayBase();
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::clear();
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::clear();
template void hkArray<hclObjectSpaceDeformer::LocalBlockP, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::getCapacity() const;
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::getCapacity() const;
