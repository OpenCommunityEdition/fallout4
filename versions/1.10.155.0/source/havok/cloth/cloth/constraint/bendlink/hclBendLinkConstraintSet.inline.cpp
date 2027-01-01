// The inline functions and templates of headers that the original's compiler wrote out for hclBendLinkConstraintSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintset.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkArray<hclBendLinkConstraintSet::Link, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBendLinkConstraintSet::Link>::hkArrayBase();
template hclBendLinkConstraintSet::Link const * hkArrayBase<hclBendLinkConstraintSet::Link>::begin() const;
template int hkArrayBase<hclBendLinkConstraintSet::Link>::getSize() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
#endif
