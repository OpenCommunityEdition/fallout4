// The inline functions and templates of headers that the original's compiler wrote out for hkpGenericConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"
#endif

#ifdef BETAVERSION
template hkArray<hkpConstraintMotor *, hkContainerHeapAllocator>::hkArray<hkpConstraintMotor *, hkContainerHeapAllocator>();
template hkArrayBase<hkpConstraintMotor *>::hkArrayBase<hkpConstraintMotor *>();
template hkArray<hkpConstraintMotor *, hkContainerHeapAllocator>::~hkArray<hkpConstraintMotor *, hkContainerHeapAllocator>();
template hkArrayBase<hkpConstraintMotor *>::~hkArrayBase<hkpConstraintMotor *>();
template hkpConstraintMotor *& hkArrayBase<hkpConstraintMotor *>::operator[](int);
template void hkArrayBase<hkpConstraintMotor *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpConstraintMotor *>::clear();
template void hkArray<hkpConstraintMotor *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkpConstraintMotor *>::getCapacity() const;
template int hkArrayBase<hkpConstraintMotor *>::getSize() const;
#endif
