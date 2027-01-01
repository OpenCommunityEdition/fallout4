// The inline functions and templates of headers that the original's compiler wrote out for hclMeshBoneDeformOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclMeshBoneDeformOperator;

#include "havok/cloth/cloth/operator/meshbonedeform/hclmeshbonedeformoperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclMeshBoneDeformOperator::TriangleBonePair>(hclMeshBoneDeformOperator::TriangleBonePair *, int, hkTrait::TraitBool<0>);
template hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::~hkArrayBase();
template void hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::clear();
template void hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::getCapacity() const;
