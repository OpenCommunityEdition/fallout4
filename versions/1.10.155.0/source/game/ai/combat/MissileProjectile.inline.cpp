// The inline functions and templates of headers that the original's compiler wrote out for MissileProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) BGSCameraShot;
class __declspec(dllexport) Projectile;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/projectile.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/objects/bgsprojectile.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTArrayConstIterator<Projectile::ImpactData>::BSTArrayConstIterator(Projectile::ImpactData const *);
template BSTArrayIterator<Projectile::ImpactData>::BSTArrayIterator(Projectile::ImpactData *);
template BSTArrayConstIterator<Projectile::ImpactData>::~BSTArrayConstIterator();
template BSTArrayIterator<Projectile::ImpactData>::~BSTArrayIterator();
template bool NiPointer<bhkNPCollisionObject>::operator==(bhkNPCollisionObject *) const;
template bool BSTArrayConstIterator<Projectile::ImpactData>::operator!=(BSTArrayConstIterator<Projectile::ImpactData> const &) const;
template Projectile::ImpactData const & BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template Projectile::ImpactData & BSTArrayIterator<Projectile::ImpactData>::operator*() const;
template BSTArrayIterator<Projectile::ImpactData> & BSTArrayIterator<Projectile::ImpactData>::operator++();
template Projectile::ImpactData & BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::GetLast();
template struct Emit<const NiPointer<NiAVObject> & (Projectile::*)() const, &Projectile::QTargetLimbObj>;
template BSTArrayIterator<Projectile::ImpactData> BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<Projectile::ImpactData> BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::end();
