// The inline functions and templates of headers that the original's compiler wrote out for ArrowProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Projectile;
class __declspec(dllexport) BGSMaterialType;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/combat/projectile.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

template Projectile::ImpactData & BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::operator[](unsigned int);
