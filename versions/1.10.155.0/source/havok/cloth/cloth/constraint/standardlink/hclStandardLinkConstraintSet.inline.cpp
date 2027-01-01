// The inline functions and templates of headers that the original's compiler wrote out for hclStandardLinkConstraintSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkArray<hclStandardLinkConstraintSet::Link, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclStandardLinkConstraintSet::Link>::hkArrayBase();
template hclStandardLinkConstraintSet::Link const * hkArrayBase<hclStandardLinkConstraintSet::Link>::begin() const;
template int hkArrayBase<hclStandardLinkConstraintSet::Link>::getSize() const;
