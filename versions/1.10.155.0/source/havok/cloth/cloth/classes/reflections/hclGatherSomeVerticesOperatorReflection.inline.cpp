// The inline functions and templates of headers that the original's compiler wrote out for hclGatherSomeVerticesOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclGatherSomeVerticesOperator;

#include "havok/cloth/cloth/operator/vertexgather/hclgathersomeverticesoperator.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclGatherSomeVerticesOperator::VertexPair>(hclGatherSomeVerticesOperator::VertexPair *, int, hkTrait::TraitBool<0>);
template hkArray<hclGatherSomeVerticesOperator::VertexPair, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclGatherSomeVerticesOperator::VertexPair>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclGatherSomeVerticesOperator::VertexPair, hkContainerHeapAllocator>::~hkArray<hclGatherSomeVerticesOperator::VertexPair, hkContainerHeapAllocator>();
template hkArrayBase<hclGatherSomeVerticesOperator::VertexPair>::~hkArrayBase<hclGatherSomeVerticesOperator::VertexPair>();
template void hkArrayBase<hclGatherSomeVerticesOperator::VertexPair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclGatherSomeVerticesOperator::VertexPair>::clear();
template void hkArray<hclGatherSomeVerticesOperator::VertexPair, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclGatherSomeVerticesOperator::VertexPair>::getCapacity() const;
