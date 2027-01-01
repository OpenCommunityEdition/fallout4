// The inline functions and templates of headers that the original's compiler wrote out for hclUpdateSomeVertexFramesOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclUpdateSomeVertexFramesOperator;

#include "havok/cloth/cloth/operator/updatevertexframes/hclupdatesomevertexframesoperator.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclUpdateSomeVertexFramesOperator::Triangle>(hclUpdateSomeVertexFramesOperator::Triangle *, int, hkTrait::TraitBool<0>);
template hkArray<hclUpdateSomeVertexFramesOperator::Triangle, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclUpdateSomeVertexFramesOperator::Triangle, hkContainerHeapAllocator>::~hkArray<hclUpdateSomeVertexFramesOperator::Triangle, hkContainerHeapAllocator>();
template hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::~hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>();
template void hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::clear();
template void hkArray<hclUpdateSomeVertexFramesOperator::Triangle, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::getCapacity() const;
