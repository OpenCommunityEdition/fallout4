// The inline functions and templates of headers that the original's compiler wrote out for hknpMotionUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::construct<hknpSolverVelocity>(hknpSolverVelocity *, int, hkTrait::TraitBool<0>);
template void const * hkAddByteOffsetConst<void>(void const *, __int64);
#endif
