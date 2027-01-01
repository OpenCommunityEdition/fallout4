// The inline functions and templates of headers that the original's compiler wrote out for BeamProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BeamProjectileImpactEvent;
class __declspec(dllexport) Setting;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) NiPSysCylinderEmitter;
class __declspec(dllexport) Projectile;
class __declspec(dllexport) VATS;
class __declspec(dllexport) bhkCollisionQueryRequest;
class __declspec(dllexport) NiAVObject;

#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bshavok/bhkcollisionquery.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsprocedurallightningcontroller.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/combat/beamprojectile.h"
#include "game/ai/combat/beamprojectile.local.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/combat/vats.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/niparticle/nipsyscylinderemitter.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSProceduralGeomEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSProceduralGeomEvent> *const &);
template unsigned int Find<BSTEventSink<BSProceduralGeomEvent> *, ArrayEqualFunctor<BSTEventSink<BSProceduralGeomEvent> *, BSTEventSink<BSProceduralGeomEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSProceduralGeomEvent> *>(BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSProceduralGeomEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSProceduralGeomEvent> *, BSTEventSink<BSProceduralGeomEvent> *> const &);
template unsigned int Find<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSProceduralGeomEvent> *>(BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSProceduralGeomEvent> *const &);
template bool IsInArray<BSTEventSink<BSProceduralGeomEvent> *, ArrayEqualFunctor<BSTEventSink<BSProceduralGeomEvent> *, BSTEventSink<BSProceduralGeomEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSProceduralGeomEvent> *>(BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSProceduralGeomEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSProceduralGeomEvent> *, BSTEventSink<BSProceduralGeomEvent> *> const &);
template bool IsInArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSProceduralGeomEvent> *>(BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSProceduralGeomEvent> *const &);
template BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BeamProjectileImpactEvent> *>::BSTArrayConstIterator(BSTEventSink<BeamProjectileImpactEvent> *const *);
template BSTArrayIterator<BSTEventSink<BeamProjectileImpactEvent> *>::BSTArrayIterator(BSTEventSink<BeamProjectileImpactEvent> **);
template BSTEventSource<BeamProjectileImpactEvent>::BSTEventSource();
template SettingT<INISettingCollection>::SettingT(char const *, char);
template BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BeamProjectileImpactEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BeamProjectileImpactEvent> *>::~BSTArrayIterator();
template BSTEventSink<BSProceduralGeomEvent>::~BSTEventSink();
template void hkRefPtr<hknpBSWorld const>::operator=(hknpBSWorld const *);
template bool BSTArrayConstIterator<BSTEventSink<BeamProjectileImpactEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BeamProjectileImpactEvent> *> const &) const;
template BSTEventSink<BSProceduralGeomEvent> *const & BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BeamProjectileImpactEvent> *& BSTArrayIterator<BSTEventSink<BeamProjectileImpactEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BeamProjectileImpactEvent> *> & BSTArrayIterator<BSTEventSink<BeamProjectileImpactEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSProceduralGeomEvent> *, BSTEventSink<BSProceduralGeomEvent> *>::operator()(BSTEventSink<BSProceduralGeomEvent> *const &, BSTEventSink<BSProceduralGeomEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSProceduralGeomEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (Projectile::*)() const, &Projectile::GetDesiredTarget>;
template Projectile::ImpactData & BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::GetFirst();
template void BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BeamProjectileImpactEvent>::Notify(BeamProjectileImpactEvent const &);
template void BSTEventSource<BSProceduralGeomEvent>::RegisterSink(BSTEventSink<BSProceduralGeomEvent> *);
template void BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BSProceduralGeomEvent>::UnregisterSink(BSTEventSink<BSProceduralGeomEvent> *);
template BSTArrayIterator<BSTEventSink<BeamProjectileImpactEvent> *> BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BeamProjectileImpactEvent> *> BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator>::end();
