// The inline functions and templates of headers that the original's compiler wrote out for hkpConstraintSolverSetup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpBuildJacobianTaskCollection;
class __declspec(dllexport) hkpBuildJacobianTaskHeader;
class __declspec(dllexport) hkpSolveJacobiansTaskCollection;
class __declspec(dllexport) hkConstraintInternal;
class __declspec(dllexport) hkpConstraintInstance;
class __declspec(dllexport) hkpMotion;
class __declspec(dllexport) hkpVelocityAccumulator;
class __declspec(dllexport) hkMemoryRouter;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/array/hksmallarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/constraintsolver/solve/hkpsolve.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"

float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkMemoryAllocator::_bufFree<char>(void *, int);

template void hkArrayUtil::constructWithCopy<hkConstraintInternal const *>(hkConstraintInternal const **, int, hkConstraintInternal const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkConstraintInternal const *>(hkConstraintInternal const **, int, hkTrait::TraitBool<1>);
template hkpConstraintAtom * hkAddByteOffset<hkpConstraintAtom>(hkpConstraintAtom *, __int64);
template hkpImpulseLimitBreachedHeader * hkAddByteOffset<hkpImpulseLimitBreachedHeader>(hkpImpulseLimitBreachedHeader *, __int64);
template hkpVelocityAccumulator * hkAddByteOffset<hkpVelocityAccumulator>(hkpVelocityAccumulator *, __int64);
template hkpVelocityAccumulator const * hkAddByteOffsetConst<hkpVelocityAccumulator>(hkpVelocityAccumulator const *, __int64);
template unsigned __int64 hkClearBits<unsigned __int64, int>(unsigned __int64, int);
template char * hkMemSolverBufAlloc<char>(int &);
template void hkMemSolverBufFree<char>(char *, int);
template hkArray<hkConstraintInternal const *, hkContainerHeapAllocator>::hkArray(hkConstraintInternal const **, int, int);
template hkArrayBase<hkConstraintInternal const *>::hkArrayBase(hkConstraintInternal const **, int, int);
template hkInplaceArray<hkConstraintInternal const *, 256, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<hkConstraintInternal const *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkConstraintInternal const *>::~hkArrayBase();
template hkInplaceArray<hkConstraintInternal const *, 256, hkContainerHeapAllocator>::~hkInplaceArray();
template hkConstraintInternal const *& hkArrayBase<hkConstraintInternal const *>::operator[](int);
template void hkArrayBase<hkConstraintInternal const *>::_clearAndDeallocate(hkMemoryAllocator &);

template void hkArrayBase<hkConstraintInternal const *>::_pushBack(hkMemoryAllocator &, hkConstraintInternal const *const &);
template hkConstraintInternal const * hkSmallArray<hkConstraintInternal>::begin() const;
template void hkArrayBase<hkConstraintInternal const *>::clear();
template void hkArray<hkConstraintInternal const *, hkContainerHeapAllocator>::clearAndDeallocate();
template hkConstraintInternal const * hkSmallArray<hkConstraintInternal>::end() const;

template int hkArrayBase<hkConstraintInternal const *>::getCapacity() const;

template int hkArrayBase<hkConstraintInternal const *>::getSize() const;
template void hkArray<hkConstraintInternal const *, hkContainerHeapAllocator>::pushBack(hkConstraintInternal const *const &);
