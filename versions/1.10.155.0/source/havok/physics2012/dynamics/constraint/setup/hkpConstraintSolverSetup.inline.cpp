// The inline functions and templates of headers that the original's compiler wrote out for hkpConstraintSolverSetup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkMemoryRouter;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/constraintsolver/solve/hkpsolve.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#endif

#ifdef BETAVERSION
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkMemoryAllocator::_bufFree<char>(void *, int);
template hkpConstraintAtom * hkAddByteOffset<hkpConstraintAtom>(hkpConstraintAtom *, __int64);
template hkpImpulseLimitBreachedHeader * hkAddByteOffset<hkpImpulseLimitBreachedHeader>(hkpImpulseLimitBreachedHeader *, __int64);
template hkpVelocityAccumulator * hkAddByteOffset<hkpVelocityAccumulator>(hkpVelocityAccumulator *, __int64);
template hkpVelocityAccumulator const * hkAddByteOffsetConst<hkpVelocityAccumulator>(hkpVelocityAccumulator const *, __int64);
template char * hkMemSolverBufAlloc<char>(int &);
template void hkMemSolverBufFree<char>(char *, int);
#endif
