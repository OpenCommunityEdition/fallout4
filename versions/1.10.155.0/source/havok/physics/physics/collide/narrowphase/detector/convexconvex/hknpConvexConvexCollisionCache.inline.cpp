// The inline functions and templates of headers that the original's compiler wrote out for hknpConvexConvexCollisionCache.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpMaterial;
struct __declspec(dllexport) hknpManifoldCollisionCache;
class __declspec(dllexport) hknpSignedDistanceFieldChildCollisionCache;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpsigneddistancecollisioncache.h"
#include "havok/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
hkEnum<hknpMaterial::CombinePolicy, unsigned char> (*phkMath_max2_hkEnum_hknpMaterial_CombinePolicy_unsigned_char_hkEnum_hknpMaterial_CombinePolicy_unsigned_char)(hkEnum<hknpMaterial::CombinePolicy, unsigned char>, hkEnum<hknpMaterial::CombinePolicy, unsigned char>) = &hkMath::max2<hkEnum<hknpMaterial::CombinePolicy, unsigned char>, hkEnum<hknpMaterial::CombinePolicy, unsigned char> >;
template hknpContactPointSolverProperties * hkAddByteOffset<hknpContactPointSolverProperties>(hknpContactPointSolverProperties *, __int64);
