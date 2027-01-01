// The inline functions and templates of headers that the original's compiler wrote out for hclLocalRangeConstraintSetCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/localrange/hcllocalrangeconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::hkArrayBase();
template void hkEnum<hclLocalRangeConstraintSet::ShapeType, unsigned int>::operator=(hclLocalRangeConstraintSet::ShapeType);
template hclLocalRangeConstraintSet::LocalConstraint const & hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::operator[](int) const;
template struct EmitConversion<hkEnum<hclLocalRangeConstraintSet::ShapeType, unsigned int>, hclLocalRangeConstraintSet::ShapeType>;
template int hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::getSize() const;
