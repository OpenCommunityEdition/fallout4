// The inline functions and templates of headers that the original's compiler wrote out for hclUpdateSomeVertexFramesOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/updatevertexframes/hclupdatesomevertexframesoperator.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclUpdateSomeVertexFramesOperator::Triangle, hkContainerHeapAllocator>::hkArray<hclUpdateSomeVertexFramesOperator::Triangle, hkContainerHeapAllocator>();
template hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>();
template hclUpdateSomeVertexFramesOperator::Triangle const & hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::operator[](int) const;
template hclUpdateSomeVertexFramesOperator::Triangle const * hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::begin() const;
template int hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::getSize() const;
