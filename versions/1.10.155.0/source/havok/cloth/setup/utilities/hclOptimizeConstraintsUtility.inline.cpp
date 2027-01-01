// The inline functions and templates of headers that the original's compiler wrote out for hclOptimizeConstraintsUtility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintset.h"
#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintset.h"
#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintset.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/queue/hkqueue.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/queue/hkqueue.h"

__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
float (*phkMath_floor)(const float) = &hkMath::floor;
template hkArray<unsigned int, hkContainerHeapAllocator> * hkMemoryAllocator::_bufAlloc<hkArray<unsigned int, hkContainerHeapAllocator>>(int &);

template void hkArrayUtil::constructWithArray<hclBendLinkConstraintSet::Link>(hclBendLinkConstraintSet::Link *, int, hclBendLinkConstraintSet::Link const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hclStandardLinkConstraintSet::Link>(hclStandardLinkConstraintSet::Link *, int, hclStandardLinkConstraintSet::Link const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclBendLinkConstraintSet::Link>(hclBendLinkConstraintSet::Link *, int, hclBendLinkConstraintSet::Link const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclStandardLinkConstraintSet::Link>(hclStandardLinkConstraintSet::Link *, int, hclStandardLinkConstraintSet::Link const &, hkTrait::TraitBool<0>);

template hclBendLinkConstraintSet::Link const * hkAddByteOffsetConst<hclBendLinkConstraintSet::Link>(hclBendLinkConstraintSet::Link const *, __int64);
template hclStandardLinkConstraintSet::Link const * hkAddByteOffsetConst<hclStandardLinkConstraintSet::Link>(hclStandardLinkConstraintSet::Link const *, __int64);







template hkArray<hkArray<unsigned int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray(int);





template hkArray<hclBendLinkConstraintSet::Link, hkContainerHeapAllocator> & hkArray<hclBendLinkConstraintSet::Link, hkContainerHeapAllocator>::operator=(hkArray<hclBendLinkConstraintSet::Link, hkContainerHeapAllocator> const &);
template hkArray<hclStandardLinkConstraintSet::Link, hkContainerHeapAllocator> & hkArray<hclStandardLinkConstraintSet::Link, hkContainerHeapAllocator>::operator=(hkArray<hclStandardLinkConstraintSet::Link, hkContainerHeapAllocator> const &);



template void hkArrayBase<hclBendLinkConstraintSet::Link>::_pushBack(hkMemoryAllocator &, hclBendLinkConstraintSet::Link const &);
template void hkArrayBase<hclStandardLinkConstraintSet::Link>::_pushBack(hkMemoryAllocator &, hclStandardLinkConstraintSet::Link const &);




template void hkArrayBase<hclBendLinkConstraintSet::Link>::copy(hclBendLinkConstraintSet::Link *, hclBendLinkConstraintSet::Link const *, int);
template void hkArrayBase<hclStandardLinkConstraintSet::Link>::copy(hclStandardLinkConstraintSet::Link *, hclStandardLinkConstraintSet::Link const *, int);
template hkArrayBase<hclBendLinkConstraintSet::Link> & hkArrayBase<hclBendLinkConstraintSet::Link>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclBendLinkConstraintSet::Link> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hclStandardLinkConstraintSet::Link> & hkArrayBase<hclStandardLinkConstraintSet::Link>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclStandardLinkConstraintSet::Link> const &, hkTrait::TraitBool<0>);






template void hkArray<hclBendLinkConstraintSet::Link, hkContainerHeapAllocator>::pushBack(hclBendLinkConstraintSet::Link const &);
template void hkArray<hclStandardLinkConstraintSet::Link, hkContainerHeapAllocator>::pushBack(hclStandardLinkConstraintSet::Link const &);


