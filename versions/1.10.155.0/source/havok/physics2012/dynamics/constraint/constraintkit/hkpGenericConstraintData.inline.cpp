// The inline functions and templates of headers that the original's compiler wrote out for hkpGenericConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_hkToIntFast)(const float) = &hkMath::hkToIntFast;
template hkArray<hkpConstraintMotor *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkpConstraintMotor *>::hkArrayBase();
template hkArray<hkpConstraintMotor *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkpConstraintMotor *>::~hkArrayBase();
template hkpConstraintMotor *& hkArrayBase<hkpConstraintMotor *>::operator[](int);
template void hkArrayBase<hkpConstraintMotor *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpConstraintMotor *>::clear();
template void hkArray<hkpConstraintMotor *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkpConstraintMotor *>::getCapacity() const;
template int hkArrayBase<hkpConstraintMotor *>::getSize() const;
