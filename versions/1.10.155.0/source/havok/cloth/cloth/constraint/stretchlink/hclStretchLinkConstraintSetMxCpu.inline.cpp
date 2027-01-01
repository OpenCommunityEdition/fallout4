// The inline functions and templates of headers that the original's compiler wrote out for hclStretchLinkConstraintSetMxCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintsetmx.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hclStretchLinkConstraintSetMx::Batch const * hkAddByteOffsetConst<hclStretchLinkConstraintSetMx::Batch>(hclStretchLinkConstraintSetMx::Batch const *, __int64);
template hkArray<hclStretchLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::hkArray();
template hkArray<hclStretchLinkConstraintSetMx::Single, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::hkArrayBase();
template hkArrayBase<hclStretchLinkConstraintSetMx::Single>::hkArrayBase();
template hclStretchLinkConstraintSetMx::Batch const * hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::begin() const;
template int hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::getSize() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_forcePrefetch_512)(const void *) = &hkMath::forcePrefetch<512>;
#endif
