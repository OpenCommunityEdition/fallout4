// The inline functions and templates of headers that the original's compiler wrote out for hkpGenericConstraintScheme.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"
#endif

#ifdef BETAVERSION
template hkArray<int, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkpConstraintMotor *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<int>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkpConstraintMotor *>::hkArrayBase(hkFinishLoadedObjectFlag);
#endif
