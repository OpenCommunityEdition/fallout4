// The inline functions and templates of headers that the original's compiler wrote out for hkpConstraintConstructionKit.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"

template void hkpConstraintInfo::add<hkpJacobianSchemaInfo::AngularFriction1D>();




template int const * hkArrayBase<int>::end() const;

template void hkArray<hkpConstraintMotor *, hkContainerHeapAllocator>::pushBack(hkpConstraintMotor *const &);
