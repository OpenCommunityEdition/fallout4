// The inline functions and templates of headers that the original's compiler wrote out for hclBendStiffnessConstraintSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkArray<hclBendStiffnessConstraintSet::Link, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBendStiffnessConstraintSet::Link>::hkArrayBase();
template hclBendStiffnessConstraintSet::Link const * hkArrayBase<hclBendStiffnessConstraintSet::Link>::begin() const;
template int hkArrayBase<hclBendStiffnessConstraintSet::Link>::getSize() const;
