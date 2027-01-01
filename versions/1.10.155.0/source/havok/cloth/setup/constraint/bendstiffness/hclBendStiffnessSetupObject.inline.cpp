// The inline functions and templates of headers that the original's compiler wrote out for hclBendStiffnessSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBendStiffnessConstraintSet;
class __declspec(dllexport) hclBendStiffnessConstraintSetMx;

#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintset.h"
#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintsetmx.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
float (*phkMath_floor)(const float) = &hkMath::floor;
template void hkArrayUtil::construct<hclBendStiffnessConstraintSetMx::Batch>(hclBendStiffnessConstraintSetMx::Batch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclBendStiffnessConstraintSet::Link>(hclBendStiffnessConstraintSet::Link *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclBendStiffnessConstraintSetMx::Single>(hclBendStiffnessConstraintSetMx::Single *, int, hkTrait::TraitBool<0>);













template hclBendStiffnessConstraintSetMx::Batch & hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::operator[](int);


template hclBendStiffnessConstraintSet::Link & hkArrayBase<hclBendStiffnessConstraintSet::Link>::operator[](int);
template hclBendStiffnessConstraintSetMx::Single & hkArrayBase<hclBendStiffnessConstraintSetMx::Single>::operator[](int);



template hkResult hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclBendStiffnessConstraintSet::Link>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclBendStiffnessConstraintSetMx::Single>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclBendStiffnessConstraintSet::Link>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclBendStiffnessConstraintSetMx::Single>::_setSize(hkMemoryAllocator &, int);









template void hkArray<hclBendStiffnessConstraintSetMx::Batch, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclBendStiffnessConstraintSet::Link, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclBendStiffnessConstraintSetMx::Single, hkContainerHeapAllocator>::setSize(int);
