// The inline functions and templates of headers that the original's compiler wrote out for hclMeshMeshDeformOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclMeshMeshDeformOperator;

#include "havok/cloth/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hclMeshMeshDeformOperator::TriangleVertexPair>(hclMeshMeshDeformOperator::TriangleVertexPair *, int, hkTrait::TraitBool<0>);
template hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hclMeshMeshDeformOperator::ScaleNormalBehaviour, unsigned int>::hkEnum();
template hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::~hkArrayBase();
template void hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::clear();
template void hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::getCapacity() const;
