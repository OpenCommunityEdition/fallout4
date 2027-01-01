// The inline functions and templates of headers that the original's compiler wrote out for hkpGenericConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics2012/dynamics/constraint/constraintkit/hkpgenericconstraintscheme.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_hkToIntFast)(const float) = &hkMath::hkToIntFast;
template void hkArrayUtil::destruct<hkpConstraintModifier *>(hkpConstraintModifier **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkpConstraintMotor *>(hkpConstraintMotor **, int, hkTrait::TraitBool<1>);
template hkArray<hkpConstraintModifier *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkpConstraintMotor *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkpConstraintModifier *>::hkArrayBase();
template hkArrayBase<hkpConstraintMotor *>::hkArrayBase();
template hkArray<hkpConstraintModifier *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkpConstraintMotor *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkpConstraintModifier *>::~hkArrayBase();
template hkArrayBase<hkpConstraintMotor *>::~hkArrayBase();
template hkpConstraintMotor *& hkArrayBase<hkpConstraintMotor *>::operator[](int);
template void hkArrayBase<hkpConstraintModifier *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpConstraintMotor *>::_clearAndDeallocate(hkMemoryAllocator &);
template hkpConstraintModifier ** hkArrayBase<hkpConstraintModifier *>::begin();
template void hkArrayBase<hkpConstraintModifier *>::clear();
template void hkArrayBase<hkpConstraintMotor *>::clear();
template void hkArray<hkpConstraintModifier *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpConstraintMotor *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkpConstraintModifier *>::getCapacity() const;
template int hkArrayBase<hkpConstraintMotor *>::getCapacity() const;
template int hkArrayBase<hkpConstraintMotor *>::getSize() const;
