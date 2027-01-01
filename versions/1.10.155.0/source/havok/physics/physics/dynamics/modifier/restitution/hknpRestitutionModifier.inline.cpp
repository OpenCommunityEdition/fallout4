// The inline functions and templates of headers that the original's compiler wrote out for hknpRestitutionModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpManifoldCollisionCache;

#include <xmmintrin.h>
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/dynamics/modifier/restitution/hknprestitutionmodifier.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
