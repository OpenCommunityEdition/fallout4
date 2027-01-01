// The inline functions and templates of headers that the original's compiler wrote out for hknpConvexConvexCollisionCache.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#endif

template hknpContactPointSolverProperties * hkAddByteOffset<hknpContactPointSolverProperties>(hknpContactPointSolverProperties *, __int64);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
hkEnum<hknpMaterial::CombinePolicy, unsigned char> (*phkMath_max2_hkEnum_hknpMaterial_CombinePolicy_unsigned_char_hkEnum_hknpMaterial_CombinePolicy_unsigned_char)(hkEnum<hknpMaterial::CombinePolicy, unsigned char>, hkEnum<hknpMaterial::CombinePolicy, unsigned char>) = &hkMath::max2<hkEnum<hknpMaterial::CombinePolicy, unsigned char>, hkEnum<hknpMaterial::CombinePolicy, unsigned char> >;
#endif
