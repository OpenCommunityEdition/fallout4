// The inline functions and templates of headers that the original's compiler wrote out for ConeProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Projectile;
class __declspec(dllexport) BGSProjectile;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/combat/projectile.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/convex/sphere/hknpsphereshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template unsigned int Find<hknpBodyId, ArrayEqualFunctor<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator, hknpBodyId>(BSTArray<hknpBodyId, BSTArrayHeapAllocator> const &, hknpBodyId const &, unsigned int, ArrayEqualFunctor<hknpBodyId, hknpBodyId> const &);
template unsigned int Find<hknpBodyId, BSTArrayHeapAllocator, hknpBodyId>(BSTArray<hknpBodyId, BSTArrayHeapAllocator> const &, hknpBodyId const &, unsigned int);
template hknpSphereShape * hkRefPtr<hknpSphereShape>::operator->() const;
template unsigned int BSTArray<hknpBodyId, BSTArrayHeapAllocator>::Add(hknpBodyId &&);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
#endif
