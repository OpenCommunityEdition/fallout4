// The inline functions and templates of headers that the original's compiler wrote out for hclBlendSomeVerticesOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/blend/hclblendsomeverticesoperator.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclBlendSomeVerticesOperator::BlendEntry, hkContainerHeapAllocator>::hkArray<hclBlendSomeVerticesOperator::BlendEntry, hkContainerHeapAllocator>();
template hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>::hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>();
template hclBlendSomeVerticesOperator::BlendEntry const & hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>::operator[](int) const;
template int hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>::getSize() const;
