// The inline functions and templates of headers that the original's compiler wrote out for hclStretchLinkConstraintSetMxCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_forcePrefetch_512)(const void *) = &hkMath::forcePrefetch<512>;
template hclStretchLinkConstraintSetMx::Batch const * hkAddByteOffsetConst<hclStretchLinkConstraintSetMx::Batch>(hclStretchLinkConstraintSetMx::Batch const *, __int64);
template hkArray<hclStretchLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::hkArray();
template hkArray<hclStretchLinkConstraintSetMx::Single, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::hkArrayBase();
template hkArrayBase<hclStretchLinkConstraintSetMx::Single>::hkArrayBase();
template hclStretchLinkConstraintSetMx::Batch const * hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::begin() const;
template int hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::getSize() const;
