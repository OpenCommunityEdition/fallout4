// The inline functions and templates of headers that the original's compiler wrote out for hkpConstraintSolverSetup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpBuildJacobianTaskCollection;
class __declspec(dllexport) hkpSolveJacobiansTaskCollection;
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



template hkpConstraintAtom * hkAddByteOffset<hkpConstraintAtom>(hkpConstraintAtom *, __int64);
template hkpImpulseLimitBreachedHeader * hkAddByteOffset<hkpImpulseLimitBreachedHeader>(hkpImpulseLimitBreachedHeader *, __int64);
template hkpVelocityAccumulator * hkAddByteOffset<hkpVelocityAccumulator>(hkpVelocityAccumulator *, __int64);
template hkpVelocityAccumulator const * hkAddByteOffsetConst<hkpVelocityAccumulator>(hkpVelocityAccumulator const *, __int64);
template unsigned __int64 hkClearBits<unsigned __int64, int>(unsigned __int64, int);
template char * hkMemSolverBufAlloc<char>(int &);
template void hkMemSolverBufFree<char>(char *, int);



















