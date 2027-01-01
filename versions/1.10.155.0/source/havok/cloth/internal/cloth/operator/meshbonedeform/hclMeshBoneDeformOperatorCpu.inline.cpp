// The inline functions and templates of headers that the original's compiler wrote out for hclMeshBoneDeformOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/meshbonedeform/hclmeshbonedeformoperator.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::hkArrayBase();
template hclMeshBoneDeformOperator::TriangleBonePair const & hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::operator[](int) const;
