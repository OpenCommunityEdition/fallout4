// The inline functions and templates of headers that the original's compiler wrote out for hclBlendSomeVerticesOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBlendSomeVerticesOperator;
class __declspec(dllexport) hclOperator;

#include "havok/cloth/cloth/operator/blend/hclblendsomeverticesoperator.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hclBlendSomeVerticesOperator::BlendEntry>(hclBlendSomeVerticesOperator::BlendEntry *, int, hkTrait::TraitBool<0>);
template hkArray<hclBlendSomeVerticesOperator::BlendEntry, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hclOperatorType, unsigned int>::hkEnum<hclOperatorType, unsigned int>();
template hkArray<hclBlendSomeVerticesOperator::BlendEntry, hkContainerHeapAllocator>::~hkArray<hclBlendSomeVerticesOperator::BlendEntry, hkContainerHeapAllocator>();
template hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>::~hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>();
template void hkEnum<hclOperatorType, unsigned int>::operator=(hclOperatorType);
template void hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>::clear();
template void hkArray<hclBlendSomeVerticesOperator::BlendEntry, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>::getCapacity() const;
