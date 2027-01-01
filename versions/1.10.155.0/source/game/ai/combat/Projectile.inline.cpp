// The inline functions and templates of headers that the original's compiler wrote out for Projectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace InventoryKill { struct __declspec(dllexport) Event; }
class __declspec(dllexport) HealthDamageFunctor;
class __declspec(dllexport) ProjectileBeginUpdateEvent;
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) bhkPickData;
class __declspec(dllexport) Projectile;
class __declspec(dllexport) MagicItemTraversalFunctor;
class __declspec(dllexport) BGSImpactData;
class __declspec(dllexport) BGSTriggerMineExplosionEvent;
class __declspec(dllexport) BGSDecalGroup;
class __declspec(dllexport) LoadedAreaBound;
namespace AnimationSystemUtils { class __declspec(dllexport) TESModelAndAnimationHandles; }
class __declspec(dllexport) Explosion;
class __declspec(dllexport) BSMagicShaderParticles;
struct __declspec(dllexport) hknpShapeCastQueryResult;
struct __declspec(dllexport) hknpAabbQueryResult;

#include <new>
#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/combat/projectile.local.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/hknptypes.h"
#include "shared/animation/animationsystemfileloadutils.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/events/bgscombatevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/havok/loadedareabound.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bsclonepool.h"
#include "shared/misc/bsmagicshaderparticles.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &notImplementedClosestPoints>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &nopClosestPoints>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &notImplementedShapeCast>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &nopShapeCast>;
#endif
template unsigned int BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::Add<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>>(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>);
template unsigned int BGSStoryEventManager::AddEvent<BGSTriggerMineExplosionEvent>(BGSTriggerMineExplosionEvent const &);
template void BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<InventoryKill::Event> *const &>(unsigned int, unsigned int, BSTEventSink<InventoryKill::Event> *const &);
template void BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ProjectileBeginUpdateEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ProjectileBeginUpdateEvent> *const &);
template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>> const &>(unsigned int, unsigned int, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>> const &);
template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>>(unsigned int, unsigned int, BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>>);
template unsigned int Find<BSTEventSink<InventoryKill::Event> *, ArrayEqualFunctor<BSTEventSink<InventoryKill::Event> *, BSTEventSink<InventoryKill::Event> *>, BSTArrayHeapAllocator, BSTEventSink<InventoryKill::Event> *>(BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryKill::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<InventoryKill::Event> *, BSTEventSink<InventoryKill::Event> *> const &);
template unsigned int Find<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator, BSTEventSink<InventoryKill::Event> *>(BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryKill::Event> *const &);
template unsigned int Find<BSTEventSink<ProjectileBeginUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTEventSink<ProjectileBeginUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ProjectileBeginUpdateEvent> *>(BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ProjectileBeginUpdateEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTEventSink<ProjectileBeginUpdateEvent> *> const &);
template unsigned int Find<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<ProjectileBeginUpdateEvent> *>(BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ProjectileBeginUpdateEvent> *const &);
template unsigned int Find<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, Projectile *>, BSTArrayHeapAllocator, Projectile *>(BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator> const &, Projectile *const &, unsigned int, ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, Projectile *> const &);
template bool IsInArray<BSTEventSink<InventoryKill::Event> *, ArrayEqualFunctor<BSTEventSink<InventoryKill::Event> *, BSTEventSink<InventoryKill::Event> *>, BSTArrayHeapAllocator, BSTEventSink<InventoryKill::Event> *>(BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryKill::Event> *const &, ArrayEqualFunctor<BSTEventSink<InventoryKill::Event> *, BSTEventSink<InventoryKill::Event> *> const &);
template bool IsInArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator, BSTEventSink<InventoryKill::Event> *>(BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryKill::Event> *const &);
template bool IsInArray<BSTEventSink<ProjectileBeginUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTEventSink<ProjectileBeginUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ProjectileBeginUpdateEvent> *>(BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ProjectileBeginUpdateEvent> *const &, ArrayEqualFunctor<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTEventSink<ProjectileBeginUpdateEvent> *> const &);
template bool IsInArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<ProjectileBeginUpdateEvent> *>(BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ProjectileBeginUpdateEvent> *const &);
template bool IsInArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, Projectile *>, BSTArrayHeapAllocator, Projectile *>(BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator> const &, Projectile *const &, ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, Projectile *> const &);
template bool IsInArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator, Projectile *>(BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator> const &, Projectile *const &);
template bool BGSLoadGameBuffer::LoadFormID<BGSExplosion>(BGSExplosion *&);
template bool BGSLoadGameBuffer::LoadFormID<BGSMaterialType>(BGSMaterialType *&);
template BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<InventoryKill::Event> *>::BSTArrayConstIterator(BSTEventSink<InventoryKill::Event> *const *);
template BSTArrayConstIterator<BSTEventSink<ProjectileBeginUpdateEvent> *>::BSTArrayConstIterator(BSTEventSink<ProjectileBeginUpdateEvent> *const *);
template BSTArrayConstIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>::BSTArrayConstIterator(BSTArrayConstIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>> const &);
template BSTArrayConstIterator<Projectile::WobbleControl>::BSTArrayConstIterator(Projectile::WobbleControl const *);
template BSTArrayConstIterator<Projectile::WobbleControl>::BSTArrayConstIterator(BSTArrayConstIterator<Projectile::WobbleControl> const &);
template BSTArrayIterator<BSTEventSink<InventoryKill::Event> *>::BSTArrayIterator(BSTEventSink<InventoryKill::Event> **);
template BSTArrayIterator<BSTEventSink<ProjectileBeginUpdateEvent> *>::BSTArrayIterator(BSTEventSink<ProjectileBeginUpdateEvent> **);
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>::BSTArrayIterator(BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>> const &);
template BSTArrayIterator<Projectile::WobbleControl>::BSTArrayIterator(Projectile::WobbleControl *);
template BSTArrayIterator<Projectile::WobbleControl>::BSTArrayIterator(BSTArrayIterator<Projectile::WobbleControl> const &);
template BSTEventSource<InventoryKill::Event>::BSTEventSource();
template BSTEventSource<ProjectileBeginUpdateEvent>::BSTEventSource();
template BSTSingletonSDM<Projectile::Manager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<Projectile::Manager, BSTSingletonSDMOpStaticBuffer<Projectile::Manager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<Projectile::Manager>::BSTSingletonSDMOpStaticBuffer();
template BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<InventoryKill::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<ProjectileBeginUpdateEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<Projectile::WobbleControl>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<InventoryKill::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<ProjectileBeginUpdateEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<Projectile::WobbleControl>::~BSTArrayIterator();
template BSTSingletonSDM<Projectile::Manager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<Projectile::Manager, BSTSingletonSDMOpStaticBuffer<Projectile::Manager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<Projectile::Manager>::~BSTSingletonSDMOpStaticBuffer();
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>> const & BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>::operator=(BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>> const &);
template BSTArrayIterator<Projectile::WobbleControl> const & BSTArrayIterator<Projectile::WobbleControl>::operator=(BSTArrayIterator<Projectile::WobbleControl> const &);
template bool NiPointer<Projectile>::operator==(Projectile *) const;
template bool BSTArrayConstIterator<BSTEventSink<InventoryKill::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<InventoryKill::Event> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<ProjectileBeginUpdateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ProjectileBeginUpdateEvent> *> const &) const;
template bool BSTArrayConstIterator<Projectile::WobbleControl>::operator!=(BSTArrayConstIterator<Projectile::WobbleControl> const &) const;
template BSTEventSink<InventoryKill::Event> *const & BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ProjectileBeginUpdateEvent> *const & BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template Projectile::ImpactData const & BSTArrayConstIterator<Projectile::ImpactData>::operator*() const;
template BSTEventSink<InventoryKill::Event> *& BSTArrayIterator<BSTEventSink<InventoryKill::Event> *>::operator*() const;
template BSTEventSink<ProjectileBeginUpdateEvent> *& BSTArrayIterator<BSTEventSink<ProjectileBeginUpdateEvent> *>::operator*() const;
template Projectile::WobbleControl & BSTArrayIterator<Projectile::WobbleControl>::operator*() const;
template BSTArrayConstIterator<Projectile::ImpactData> & BSTArrayConstIterator<Projectile::ImpactData>::operator++();
template BSTArrayIterator<BSTEventSink<InventoryKill::Event> *> & BSTArrayIterator<BSTEventSink<InventoryKill::Event> *>::operator++();
template BSTArrayIterator<BSTEventSink<ProjectileBeginUpdateEvent> *> & BSTArrayIterator<BSTEventSink<ProjectileBeginUpdateEvent> *>::operator++();
template BSTArrayIterator<Projectile::WobbleControl> & BSTArrayIterator<Projectile::WobbleControl>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<InventoryKill::Event> *, BSTEventSink<InventoryKill::Event> *>::operator()(BSTEventSink<InventoryKill::Event> *const &, BSTEventSink<InventoryKill::Event> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTEventSink<ProjectileBeginUpdateEvent> *>::operator()(BSTEventSink<ProjectileBeginUpdateEvent> *const &, BSTEventSink<ProjectileBeginUpdateEvent> *const &) const;
template bool ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, Projectile *>::operator()(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>> const &, Projectile *const &) const;
template unsigned int BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<InventoryKill::Event> *const &);
template unsigned int BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ProjectileBeginUpdateEvent> *const &);
template unsigned int BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::Add(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>> const &);
template unsigned int BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template struct Emit<bool (Projectile::Manager::*)(Projectile *) const, &Projectile::Manager::ContainsProjectile>;
template BSClonePools * BSTSingletonSDMOpStaticBuffer<BSClonePools>::Create();
template void BSTSingletonSDMOpStaticBuffer<BSClonePools>::Destroy(BSClonePools *);
template void BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>);
template unsigned int BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<Projectile::WobbleControl>);
template void BSTSingletonSDM<BSClonePools, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSClonePools, BSTSingletonSDMOpStaticBuffer<BSClonePools>>>::InitSDM();
template void BSTSingletonSDM<BSClonePools, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSClonePools, BSTSingletonSDMOpStaticBuffer<BSClonePools>>>::KillSDM();
template void BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<InventoryKill::Event>::Notify(InventoryKill::Event const &);
template void BSTEventSource<ProjectileBeginUpdateEvent>::Notify(ProjectileBeginUpdateEvent const &);
template void * BSTSingletonSDMOpStaticBuffer<BSClonePools>::QBuffer();
template void BSTEventSource<InventoryKill::Event>::RegisterSink(BSTEventSink<InventoryKill::Event> *);
template void BSTEventSource<ProjectileBeginUpdateEvent>::RegisterSink(BSTEventSink<ProjectileBeginUpdateEvent> *);
template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>> BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>);
template BSTArrayIterator<Projectile::WobbleControl> BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<Projectile::WobbleControl>);
template void BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>> BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>);
template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<Projectile::WobbleControl> BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<Projectile::WobbleControl>);
template void BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTEventSource<InventoryKill::Event>::UnregisterSink(BSTEventSink<InventoryKill::Event> *);
template void BSTEventSource<ProjectileBeginUpdateEvent>::UnregisterSink(BSTEventSink<ProjectileBeginUpdateEvent> *);
template BSTArrayIterator<BSTEventSink<InventoryKill::Event> *> BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ProjectileBeginUpdateEvent> *> BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<Projectile::ImpactData> BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<Projectile::WobbleControl> BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<InventoryKill::Event> *> BSTArray<BSTEventSink<InventoryKill::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<ProjectileBeginUpdateEvent> *> BSTArray<BSTEventSink<ProjectileBeginUpdateEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<Projectile::ImpactData> BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<Projectile::WobbleControl> BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::end();
template unsigned __int64 hkPadSpu<unsigned __int64>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Projectile::ImpactData(); }
#pragma inline_depth()
