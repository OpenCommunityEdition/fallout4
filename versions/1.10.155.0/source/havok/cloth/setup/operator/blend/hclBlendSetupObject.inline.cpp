// The inline functions and templates of headers that the original's compiler wrote out for hclBlendSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hclBlendSomeVerticesOperator;
#endif

#ifdef BETAVERSION
#include "havok/cloth/cloth/operator/blend/hclblendsomeverticesoperator.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::constructWithArray<hclBlendSomeVerticesOperator::BlendEntry>(hclBlendSomeVerticesOperator::BlendEntry *, int, hclBlendSomeVerticesOperator::BlendEntry const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclOperator *>(hclOperator **, int, hclOperator *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hclBlendSomeVerticesOperator::BlendEntry>(hclBlendSomeVerticesOperator::BlendEntry *, int, hclBlendSomeVerticesOperator::BlendEntry const &, hkTrait::TraitBool<0>);
template hclBlendSomeVerticesOperator::BlendEntry const * hkAddByteOffsetConst<hclBlendSomeVerticesOperator::BlendEntry>(hclBlendSomeVerticesOperator::BlendEntry const *, __int64);
template hkArray<hclBlendSomeVerticesOperator::BlendEntry, hkContainerHeapAllocator> & hkArray<hclBlendSomeVerticesOperator::BlendEntry, hkContainerHeapAllocator>::operator=(hkArray<hclBlendSomeVerticesOperator::BlendEntry, hkContainerHeapAllocator> const &);
template void hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>::_pushBack(hkMemoryAllocator &, hclBlendSomeVerticesOperator::BlendEntry const &);
template hkResult hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>::copy(hclBlendSomeVerticesOperator::BlendEntry *, hclBlendSomeVerticesOperator::BlendEntry const *, int);
template hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry> & hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclBlendSomeVerticesOperator::BlendEntry> const &, hkTrait::TraitBool<0>);
template void hkArray<hclOperator *, hkContainerHeapAllocator>::pushBack(hclOperator *const &);
template void hkArray<hclBlendSomeVerticesOperator::BlendEntry, hkContainerHeapAllocator>::pushBack(hclBlendSomeVerticesOperator::BlendEntry const &);
#endif
