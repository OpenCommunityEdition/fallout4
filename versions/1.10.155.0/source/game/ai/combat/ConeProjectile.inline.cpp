// The inline functions and templates of headers that the original's compiler wrote out for ConeProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Projectile;
class __declspec(dllexport) BGSProjectile;

#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/combat/projectile.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/convex/sphere/hknpsphereshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/objects/bgsprojectile.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template unsigned int Find<hknpBodyId, ArrayEqualFunctor<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator, hknpBodyId>(BSTArray<hknpBodyId, BSTArrayHeapAllocator> const &, hknpBodyId const &, unsigned int, ArrayEqualFunctor<hknpBodyId, hknpBodyId> const &);
template unsigned int Find<hknpBodyId, BSTArrayHeapAllocator, hknpBodyId>(BSTArray<hknpBodyId, BSTArrayHeapAllocator> const &, hknpBodyId const &, unsigned int);
template hknpSphereShape * hkRefPtr<hknpSphereShape>::operator->() const;
template unsigned int BSTArray<hknpBodyId, BSTArrayHeapAllocator>::Add(hknpBodyId &&);
