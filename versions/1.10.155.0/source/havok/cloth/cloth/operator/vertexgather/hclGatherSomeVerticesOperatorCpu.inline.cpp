// The inline functions and templates of headers that the original's compiler wrote out for hclGatherSomeVerticesOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/vertexgather/hclgathersomeverticesoperator.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclGatherSomeVerticesOperator::VertexPair, hkContainerHeapAllocator>::hkArray<hclGatherSomeVerticesOperator::VertexPair, hkContainerHeapAllocator>();
template hkArrayBase<hclGatherSomeVerticesOperator::VertexPair>::hkArrayBase<hclGatherSomeVerticesOperator::VertexPair>();
template hclGatherSomeVerticesOperator::VertexPair const & hkArrayBase<hclGatherSomeVerticesOperator::VertexPair>::operator[](int) const;
template int hkArrayBase<hclGatherSomeVerticesOperator::VertexPair>::getSize() const;
