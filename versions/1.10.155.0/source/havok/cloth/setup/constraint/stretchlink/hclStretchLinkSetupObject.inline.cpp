// The inline functions and templates of headers that the original's compiler wrote out for hclStretchLinkSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclStretchLinkConstraintSet;
class __declspec(dllexport) hclStretchLinkConstraintSetMx;

#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintset.h"
#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;












template hclStretchLinkConstraintSet::Link const * hkAddByteOffsetConst<hclStretchLinkConstraintSet::Link>(hclStretchLinkConstraintSet::Link const *, __int64);


template hkArray<hkArray<bool, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();


template hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::hkArrayBase();


template hkArray<hkArray<bool, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();


template hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::~hkArrayBase();
template void hkArrayBase<bool>::operator delete(void *, unsigned __int64);

template hkArray<hclStretchLinkConstraintSet::Link, hkContainerHeapAllocator> & hkArray<hclStretchLinkConstraintSet::Link, hkContainerHeapAllocator>::operator=(hkArray<hclStretchLinkConstraintSet::Link, hkContainerHeapAllocator> const &);

template hclStretchLinkConstraintSetMx::Batch & hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::operator[](int);

template hclStretchLinkConstraintSet::Link & hkArrayBase<hclStretchLinkConstraintSet::Link>::operator[](int);
template hclStretchLinkConstraintSetMx::Single & hkArrayBase<hclStretchLinkConstraintSetMx::Single>::operator[](int);


template void hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);


template void hkArrayBase<hclStretchLinkConstraintSet::Link>::_pushBack(hkMemoryAllocator &, hclStretchLinkConstraintSet::Link const &);
template hkResult hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclStretchLinkConstraintSet::Link>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclStretchLinkConstraintSetMx::Single>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclStretchLinkConstraintSetMx::Single>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);


template void hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::clear();


template void hkArray<hkArray<bool, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();

template void hkArrayBase<hclStretchLinkConstraintSet::Link>::copy(hclStretchLinkConstraintSet::Link *, hclStretchLinkConstraintSet::Link const *, int);

template hkArrayBase<hclStretchLinkConstraintSet::Link> & hkArrayBase<hclStretchLinkConstraintSet::Link>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclStretchLinkConstraintSet::Link> const &, hkTrait::TraitBool<0>);



template int hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::getCapacity() const;



template void hkArray<hclStretchLinkConstraintSet::Link, hkContainerHeapAllocator>::pushBack(hclStretchLinkConstraintSet::Link const &);
template void hkArray<hclStretchLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclStretchLinkConstraintSetMx::Single, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkArray<bool, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
