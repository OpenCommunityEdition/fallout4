// The inline functions and templates of headers that the original's compiler wrote out for hknpSoftContactModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/dynamics/modifier/softcontact/hknpsoftcontactmodifier.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template hknpSoftContactModifier::SoftContactProperties * hknpManifoldCollisionCache::accessProperty<hknpSoftContactModifier::SoftContactProperties>(hknpManifoldCollisionCache::PropertyKey) const;
template hknpSoftContactModifier::SoftContactProperties * hknpManifoldCollisionCache::allocateProperty<hknpSoftContactModifier::SoftContactProperties>(hknpManifoldCollisionCache::PropertyKey, unsigned int);
