// The inline functions and templates of headers that the original's compiler wrote out for VATS.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IValidateGoalFunctor;
class __declspec(dllexport) Setting;
class __declspec(dllexport) NiPoint2;
class __declspec(dllexport) BGSCameraShot;
class __declspec(dllexport) BGSCameraPath;
class __declspec(dllexport) ProjectileBeginUpdateEvent;
class __declspec(dllexport) Projectile;
class __declspec(dllexport) bhkWorld;

#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/combat/vats.local.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsdeferredpathhelper.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"
#include "shared/tesforms/gameplay/bgscamerapath.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestClosePoint *);
template BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor *);
template unsigned int AddUnique<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32> &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int Find<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 32>(BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template unsigned int Find<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 32>(BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template BGSSoundCategorySnapshot * BGSDefaultObject::QFormT<BGSSoundCategorySnapshot>() const;
template TESGlobal * BGSDefaultObject::QFormT<TESGlobal>() const;
template BSTEventSink<ProjectileBeginUpdateEvent>::~BSTEventSink();
template NiPointer<Projectile> const & BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor * BSTSmartPointerIntrusiveRefCount<VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor>::Acquire(VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor *);
template unsigned int BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Add(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template Projectile::ImpactData const & BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::GetFirst() const;
template struct Emit<const BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator> & (Projectile::*)() const, &Projectile::GetImpacts>;
template PathingRequestClosePoint * BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template struct Emit<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & (BGSDeferredPathHelper::*)(), &BGSDeferredPathHelper::QRequest>;
