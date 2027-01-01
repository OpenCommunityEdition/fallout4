// The inline functions and templates of headers that the original's compiler wrote out for hknpRestitutionModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpManifoldCollisionCache;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/dynamics/modifier/restitution/hknprestitutionmodifier.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template hknpRestitutionModifier::Data * hknpManifoldCollisionCache::accessProperty<hknpRestitutionModifier::Data>(hknpManifoldCollisionCache::PropertyKey) const;
template hknpRestitutionModifier::Data * hknpManifoldCollisionCache::allocateProperty<hknpRestitutionModifier::Data>(hknpManifoldCollisionCache::PropertyKey, unsigned int);

template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)2, (hkMathDivByZeroMode)0>(hkSimdFloat32 const &);
