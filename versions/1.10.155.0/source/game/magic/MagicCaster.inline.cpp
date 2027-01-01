// The inline functions and templates of headers that the original's compiler wrote out for MagicCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CastPermanentMagicFunctor;
class __declspec(dllexport) EffectItem;
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) VATSCommand;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) VATS;
class __declspec(dllexport) BGSMaterialType;
class __declspec(dllexport) BGSExplosion;
class __declspec(dllexport) MagicItem;
class __declspec(dllexport) MagicCaster;
class __declspec(dllexport) MagicItemDataCollector;
class __declspec(dllexport) BGSCastMagicEvent;
class __declspec(dllexport) Projectile;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) ActiveEffect;

#include <new>
#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/combat/vats.h"
#include "game/ai/processlists.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magictarget.h"
#include "game/magic/magicutilities.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template unsigned int BGSStoryEventManager::AddEvent<BGSCastMagicEvent>(BGSCastMagicEvent const &);
template unsigned int Find<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, Projectile::FindMatchingProjectileFunctor, BSTArrayHeapAllocator, ProjectileLaunchData>(BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator> const &, ProjectileLaunchData const &, unsigned int, Projectile::FindMatchingProjectileFunctor const &);
template NiPointer<Projectile> Projectile::Manager::Find<Projectile::FindMatchingProjectileFunctor>(ProjectileLaunchData const &, Projectile::FindMatchingProjectileFunctor const &);
template BSContainer::ForEachResult BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::ForEach<MagicCaster::FindTargetsInAreaFunctor>(MagicCaster::FindTargetsInAreaFunctor &);
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>::BSPointerHandleSmartPointer(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> &);
template NiPointer<Projectile>::NiPointer(Projectile *);
template NiPointer<Projectile> & NiPointer<Projectile>::operator=(NiPointer<Projectile> const &);
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>> & BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>> const & BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool BSPointerHandleManagerInterface<Projectile, HandleManager>::GetSmartPointer(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> &, NiPointer<Projectile> &);
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (Explosion::*)() const, &Explosion::QCreatedRef>;
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (MagicCaster::*)(), &MagicCaster::QDesiredTarget>;
template bool BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::SetSize(unsigned int);
template Projectile * NiPointer<Projectile>::getPtr() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Projectile::FindMatchingProjectileFunctor(); }
void EmitCall2(void *p, MagicTarget * a0, Actor * a1, MagicItem * a2) { ::new (p) MagicTarget::ResultsCollector(a0, a1, a2); }
void EmitCall3(ProcessLists::GetActorsFilter *p) { p->ProcessLists::GetActorsFilter::~GetActorsFilter(); }
#pragma inline_depth()
