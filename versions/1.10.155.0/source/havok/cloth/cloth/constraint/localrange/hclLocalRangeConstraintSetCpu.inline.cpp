// The inline functions and templates of headers that the original's compiler wrote out for hclLocalRangeConstraintSetCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/constraint/localrange/hcllocalrangeconstraintset.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::hkArrayBase();
template void hkEnum<hclLocalRangeConstraintSet::ShapeType, unsigned int>::operator=(hclLocalRangeConstraintSet::ShapeType);
template hclLocalRangeConstraintSet::LocalConstraint const & hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::operator[](int) const;
template int hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::getSize() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
