// The inline functions and templates of headers that the original's compiler wrote out for BarrierProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Projectile;
class __declspec(dllexport) BGSProjectile;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/combat/barrierprojectile.h"
#include "game/ai/combat/projectile.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/objects/bgsprojectile.h"

template BSTArray<BarrierProjectile::CollisionData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BarrierProjectile::CollisionData, BSTArrayHeapAllocator>::~BSTArray();
template BarrierProjectile::CollisionData & BSTArray<BarrierProjectile::CollisionData, BSTArrayHeapAllocator>::operator[](unsigned int);
template void BSTArray<BarrierProjectile::CollisionData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BarrierProjectile::CollisionData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BarrierProjectile::CollisionData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BarrierProjectile::CollisionData, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
