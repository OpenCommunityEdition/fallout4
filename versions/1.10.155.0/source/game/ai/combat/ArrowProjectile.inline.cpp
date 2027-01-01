// The inline functions and templates of headers that the original's compiler wrote out for ArrowProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSMaterialType;
class __declspec(dllexport) Projectile;

#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/combat/projectile.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

template Projectile::ImpactData & BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::operator[](unsigned int);
