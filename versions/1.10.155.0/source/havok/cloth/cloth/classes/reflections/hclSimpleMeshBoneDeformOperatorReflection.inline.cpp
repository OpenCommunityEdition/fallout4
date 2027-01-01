// The inline functions and templates of headers that the original's compiler wrote out for hclSimpleMeshBoneDeformOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclSimpleMeshBoneDeformOperator;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/operator/meshbonedeform/hclsimplemeshbonedeformoperator.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclSimpleMeshBoneDeformOperator::TriangleBonePair>(hclSimpleMeshBoneDeformOperator::TriangleBonePair *, int, hkTrait::TraitBool<0>);
template hkArray<hclSimpleMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclSimpleMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::~hkArrayBase();
template void hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::clear();
template void hkArray<hclSimpleMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::getCapacity() const;
