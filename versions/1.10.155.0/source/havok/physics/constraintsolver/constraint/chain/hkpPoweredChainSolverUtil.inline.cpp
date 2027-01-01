// The inline functions and templates of headers that the original's compiler wrote out for hkpPoweredChainSolverUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/solve/hkpsolverinfo.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
#endif
