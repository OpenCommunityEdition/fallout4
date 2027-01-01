// The inline functions and templates of headers that the original's compiler wrote out for hkpChainBuildJacobian.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/constraint/chain/hkpchainconstraintinfo.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkpConstraintChainTriple * hkAddByteOffset<hkpConstraintChainTriple>(hkpConstraintChainTriple *, __int64);
template hkpVelocityAccumulatorOffset * hkAddByteOffset<hkpVelocityAccumulatorOffset>(hkpVelocityAccumulatorOffset *, __int64);
#endif
