// The inline functions and templates of headers that the original's compiler wrote out for hclBendStiffnessConstraintSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintset.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkArray<hclBendStiffnessConstraintSet::Link, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBendStiffnessConstraintSet::Link>::hkArrayBase();
template hclBendStiffnessConstraintSet::Link const * hkArrayBase<hclBendStiffnessConstraintSet::Link>::begin() const;
template int hkArrayBase<hclBendStiffnessConstraintSet::Link>::getSize() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
