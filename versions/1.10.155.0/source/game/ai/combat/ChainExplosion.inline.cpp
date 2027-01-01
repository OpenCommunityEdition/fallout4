// The inline functions and templates of headers that the original's compiler wrote out for ChainExplosion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Explosion;
class __declspec(dllexport) ChainExplosion;
class __declspec(dllexport) BGSExplosion;
class __declspec(dllexport) Projectile;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/combat/beamprojectile.h"
#include "game/ai/combat/chainexplosion.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/objects/bgsexplosion.h"

template void BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BeamProjectileImpactEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BeamProjectileImpactEvent> *const &);
template unsigned int Find<BSTEventSink<BeamProjectileImpactEvent> *, ArrayEqualFunctor<BSTEventSink<BeamProjectileImpactEvent> *, BSTEventSink<BeamProjectileImpactEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BeamProjectileImpactEvent> *>(BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BeamProjectileImpactEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BeamProjectileImpactEvent> *, BSTEventSink<BeamProjectileImpactEvent> *> const &);
template unsigned int Find<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator, BSTEventSink<BeamProjectileImpactEvent> *>(BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BeamProjectileImpactEvent> *const &);
template bool IsInArray<BSTEventSink<BeamProjectileImpactEvent> *, ArrayEqualFunctor<BSTEventSink<BeamProjectileImpactEvent> *, BSTEventSink<BeamProjectileImpactEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BeamProjectileImpactEvent> *>(BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BeamProjectileImpactEvent> *const &, ArrayEqualFunctor<BSTEventSink<BeamProjectileImpactEvent> *, BSTEventSink<BeamProjectileImpactEvent> *> const &);
template bool IsInArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator, BSTEventSink<BeamProjectileImpactEvent> *>(BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BeamProjectileImpactEvent> *const &);
template bool BGSLoadGameBuffer::LoadFormID<Projectile>(Projectile *&);
template void BGSSaveGameBuffer::SaveFormID<Projectile, BSUntypedPointerHandle<21, 5>>(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>, unsigned int);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> const &);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSUntypedPointerHandle<21, 5> const &);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>::BSPointerHandle();
template BSTEventSink<BeamProjectileImpactEvent>::BSTEventSink();
template BSTEventSink<BeamProjectileImpactEvent>::~BSTEventSink();
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> const & BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>::operator=(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> const &);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> const & BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>::operator=(BSUntypedPointerHandle<21, 5> const &);
template BSTEventSink<BeamProjectileImpactEvent> *const & BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<BeamProjectileImpactEvent> *, BSTEventSink<BeamProjectileImpactEvent> *>::operator()(BSTEventSink<BeamProjectileImpactEvent> *const &, BSTEventSink<BeamProjectileImpactEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BeamProjectileImpactEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Projectile, HandleManager>::CreateHandle(Projectile *);
template void BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Projectile, HandleManager>::GetCurrentHandle(Projectile const *);
template BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Projectile, HandleManager>::GetHandle(Projectile *);
template void BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BeamProjectileImpactEvent>::RegisterSink(BSTEventSink<BeamProjectileImpactEvent> *);
template void BSTArray<BSTEventSink<BeamProjectileImpactEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BeamProjectileImpactEvent>::UnregisterSink(BSTEventSink<BeamProjectileImpactEvent> *);
