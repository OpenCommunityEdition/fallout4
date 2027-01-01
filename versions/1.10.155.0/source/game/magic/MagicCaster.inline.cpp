// The inline functions and templates of headers that the original's compiler wrote out for MagicCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CastPermanentMagicFunctor;
class __declspec(dllexport) EffectItem;
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) BGSMaterialType;
class __declspec(dllexport) BGSExplosion;
class __declspec(dllexport) MagicItem;
class __declspec(dllexport) MagicCaster;
class __declspec(dllexport) MagicItemDataCollector;
class __declspec(dllexport) BGSCastMagicEvent;
class __declspec(dllexport) Projectile;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) ActiveEffect;

#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/projectile.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magictarget.h"
#include "game/magic/magicutilities.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template unsigned int BGSStoryEventManager::AddEvent<BGSCastMagicEvent>(BGSCastMagicEvent const &);
template unsigned int Find<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, Projectile::FindMatchingProjectileFunctor, BSTArrayHeapAllocator, ProjectileLaunchData>(BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator> const &, ProjectileLaunchData const &, unsigned int, Projectile::FindMatchingProjectileFunctor const &);
template BSContainer::ForEachResult BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::ForEach<MagicCaster::FindTargetsInAreaFunctor>(MagicCaster::FindTargetsInAreaFunctor &);
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>::BSPointerHandleSmartPointer(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> &);
template NiPointer<Projectile>::NiPointer(Projectile *);
template NiPointer<Projectile> & NiPointer<Projectile>::operator=(NiPointer<Projectile> const &);
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>> & BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>> const & BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool BSPointerHandleManagerInterface<Projectile, HandleManager>::GetSmartPointer(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> &, NiPointer<Projectile> &);
template bool BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::SetSize(unsigned int);
template Projectile * NiPointer<Projectile>::getPtr() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
#endif
