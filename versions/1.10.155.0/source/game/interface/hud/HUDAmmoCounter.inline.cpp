// The inline functions and templates of headers that the original's compiler wrote out for HUDAmmoCounter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstcachedcalculation.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/hudtypes.h"
#include "shared/misc/enums.h"
#ifdef BETAVERSION
#include "bscore/bscoremath.h"
#include "bscore/bstobjectarena.h"
#include "bshavok/bhkconvert.h"
#include "bsmenu/uidebug.h"
#include "bspathfinding/movementdefines.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HUDExplosiveAmmoCounterData> *const &>(unsigned int, unsigned int, BSTEventSink<HUDExplosiveAmmoCounterData> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *const &);
template void BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PlayerAmmoCountEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PlayerAmmoCountEvent> *const &);
template void BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PlayerCrosshairModeEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PlayerCrosshairModeEvent> *const &);
template void BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PlayerSetWeaponStateEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PlayerSetWeaponStateEvent> *const &);
template void BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PlayerWeaponReloadEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PlayerWeaponReloadEvent> *const &);
template BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<PlayerAmmoCountEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<HUDExplosiveAmmoCounterData> *, ArrayEqualFunctor<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTEventSink<HUDExplosiveAmmoCounterData> *>, BSTArrayHeapAllocator, BSTEventSink<HUDExplosiveAmmoCounterData> *>(BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDExplosiveAmmoCounterData> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTEventSink<HUDExplosiveAmmoCounterData> *> const &);
template unsigned int Find<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator, BSTEventSink<HUDExplosiveAmmoCounterData> *>(BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDExplosiveAmmoCounterData> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *const &);
template unsigned int Find<BSTEventSink<PlayerAmmoCountEvent> *, ArrayEqualFunctor<BSTEventSink<PlayerAmmoCountEvent> *, BSTEventSink<PlayerAmmoCountEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PlayerAmmoCountEvent> *>(BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerAmmoCountEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PlayerAmmoCountEvent> *, BSTEventSink<PlayerAmmoCountEvent> *> const &);
template unsigned int Find<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator, BSTEventSink<PlayerAmmoCountEvent> *>(BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerAmmoCountEvent> *const &);
template unsigned int Find<BSTEventSink<PlayerCrosshairModeEvent> *, ArrayEqualFunctor<BSTEventSink<PlayerCrosshairModeEvent> *, BSTEventSink<PlayerCrosshairModeEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PlayerCrosshairModeEvent> *>(BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerCrosshairModeEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PlayerCrosshairModeEvent> *, BSTEventSink<PlayerCrosshairModeEvent> *> const &);
template unsigned int Find<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator, BSTEventSink<PlayerCrosshairModeEvent> *>(BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerCrosshairModeEvent> *const &);
template unsigned int Find<BSTEventSink<PlayerSetWeaponStateEvent> *, ArrayEqualFunctor<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTEventSink<PlayerSetWeaponStateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PlayerSetWeaponStateEvent> *>(BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerSetWeaponStateEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTEventSink<PlayerSetWeaponStateEvent> *> const &);
template unsigned int Find<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator, BSTEventSink<PlayerSetWeaponStateEvent> *>(BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerSetWeaponStateEvent> *const &);
template unsigned int Find<BSTEventSink<PlayerWeaponReloadEvent> *, ArrayEqualFunctor<BSTEventSink<PlayerWeaponReloadEvent> *, BSTEventSink<PlayerWeaponReloadEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PlayerWeaponReloadEvent> *>(BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerWeaponReloadEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PlayerWeaponReloadEvent> *, BSTEventSink<PlayerWeaponReloadEvent> *> const &);
template unsigned int Find<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator, BSTEventSink<PlayerWeaponReloadEvent> *>(BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerWeaponReloadEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, ArrayEqualFunctor<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTEventSink<HUDExplosiveAmmoCounterData> *>, BSTArrayHeapAllocator, BSTEventSink<HUDExplosiveAmmoCounterData> *>(BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDExplosiveAmmoCounterData> *const &, ArrayEqualFunctor<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTEventSink<HUDExplosiveAmmoCounterData> *> const &);
template bool IsInArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator, BSTEventSink<HUDExplosiveAmmoCounterData> *>(BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDExplosiveAmmoCounterData> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *const &);
template bool IsInArray<BSTEventSink<PlayerAmmoCountEvent> *, ArrayEqualFunctor<BSTEventSink<PlayerAmmoCountEvent> *, BSTEventSink<PlayerAmmoCountEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PlayerAmmoCountEvent> *>(BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerAmmoCountEvent> *const &, ArrayEqualFunctor<BSTEventSink<PlayerAmmoCountEvent> *, BSTEventSink<PlayerAmmoCountEvent> *> const &);
template bool IsInArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator, BSTEventSink<PlayerAmmoCountEvent> *>(BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerAmmoCountEvent> *const &);
template bool IsInArray<BSTEventSink<PlayerCrosshairModeEvent> *, ArrayEqualFunctor<BSTEventSink<PlayerCrosshairModeEvent> *, BSTEventSink<PlayerCrosshairModeEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PlayerCrosshairModeEvent> *>(BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerCrosshairModeEvent> *const &, ArrayEqualFunctor<BSTEventSink<PlayerCrosshairModeEvent> *, BSTEventSink<PlayerCrosshairModeEvent> *> const &);
template bool IsInArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator, BSTEventSink<PlayerCrosshairModeEvent> *>(BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerCrosshairModeEvent> *const &);
template bool IsInArray<BSTEventSink<PlayerSetWeaponStateEvent> *, ArrayEqualFunctor<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTEventSink<PlayerSetWeaponStateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PlayerSetWeaponStateEvent> *>(BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerSetWeaponStateEvent> *const &, ArrayEqualFunctor<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTEventSink<PlayerSetWeaponStateEvent> *> const &);
template bool IsInArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator, BSTEventSink<PlayerSetWeaponStateEvent> *>(BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerSetWeaponStateEvent> *const &);
template bool IsInArray<BSTEventSink<PlayerWeaponReloadEvent> *, ArrayEqualFunctor<BSTEventSink<PlayerWeaponReloadEvent> *, BSTEventSink<PlayerWeaponReloadEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PlayerWeaponReloadEvent> *>(BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerWeaponReloadEvent> *const &, ArrayEqualFunctor<BSTEventSink<PlayerWeaponReloadEvent> *, BSTEventSink<PlayerWeaponReloadEvent> *> const &);
template bool IsInArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator, BSTEventSink<PlayerWeaponReloadEvent> *>(BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerWeaponReloadEvent> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<PlayerAmmoCountEvent>>(BSTValueRequestEvent<PlayerAmmoCountEvent> const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<PlayerCrosshairModeEvent>>(BSTValueRequestEvent<PlayerCrosshairModeEvent> const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>(BSTValueRequestEvent<PlayerSetWeaponStateEvent> const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<PlayerWeaponReloadEvent>>(BSTValueRequestEvent<PlayerWeaponReloadEvent> const &);
template void BSTGlobalEvent::RegisterSink<HUDExplosiveAmmoCounterData>(BSTEventSink<HUDExplosiveAmmoCounterData> *);
template void BSTGlobalEvent::RegisterSink<PlayerAmmoCountEvent>(BSTEventSink<PlayerAmmoCountEvent> *);
template void BSTGlobalEvent::RegisterSink<PlayerCrosshairModeEvent>(BSTEventSink<PlayerCrosshairModeEvent> *);
template void BSTGlobalEvent::RegisterSink<PlayerSetWeaponStateEvent>(BSTEventSink<PlayerSetWeaponStateEvent> *);
template void BSTGlobalEvent::RegisterSink<PlayerWeaponReloadEvent>(BSTEventSink<PlayerWeaponReloadEvent> *);
template void BSTGlobalEvent::UnregisterSink<HUDExplosiveAmmoCounterData>(BSTEventSink<HUDExplosiveAmmoCounterData> *);
template void BSTGlobalEvent::UnregisterSink<PlayerAmmoCountEvent>(BSTEventSink<PlayerAmmoCountEvent> *);
template void BSTGlobalEvent::UnregisterSink<PlayerCrosshairModeEvent>(BSTEventSink<PlayerCrosshairModeEvent> *);
template void BSTGlobalEvent::UnregisterSink<PlayerSetWeaponStateEvent>(BSTEventSink<PlayerSetWeaponStateEvent> *);
template void BSTGlobalEvent::UnregisterSink<PlayerWeaponReloadEvent>(BSTEventSink<PlayerWeaponReloadEvent> *);
template BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData && std::move<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData &>(BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData &);
template BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData && std::move<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData &>(BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData &);
template BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData && std::move<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData &>(BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData &);
template BSStaticStringT<64>::BSStaticStringT();
template BSStringT<char, 64, ::FixedLengthMemoryManagementPol>::BSStringT();
template BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> **);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> **);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> **);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> **);
template BSTEventSink<PlayerAmmoCountEvent>::BSTEventSink();
template BSTEventSink<PlayerCrosshairModeEvent>::BSTEventSink();
template BSTEventSink<PlayerSetWeaponStateEvent>::BSTEventSink();
template BSTEventSink<PlayerWeaponReloadEvent>::BSTEventSink();
template BSTEventSource<HUDExplosiveAmmoCounterData>::BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>::BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>::BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>::BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>::BSTEventSource();
template BSTEventSource<PlayerAmmoCountEvent>::BSTEventSource();
template BSTEventSource<PlayerCrosshairModeEvent>::BSTEventSource();
template BSTEventSource<PlayerSetWeaponStateEvent>::BSTEventSource();
template BSTEventSource<PlayerWeaponReloadEvent>::BSTEventSource();
template BSTOptional<unsigned int>::BSTOptional();
template BSTOptional<PlayerAmmoCounts>::BSTOptional(BSTOptional<PlayerAmmoCounts> const &);
template BSTOptional<PlayerAmmoCounts>::BSTOptional();
template BSTOptional<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::BSTOptional();
template BSTOptional<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::BSTOptional();
template BSTOptional<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::BSTOptional();
template BSTOptional<CrosshairMode>::BSTOptional(BSTOptional<CrosshairMode> const &);
template BSTOptional<CrosshairMode>::BSTOptional();
template BSTOptional<WEAPON_STATE>::BSTOptional(BSTOptional<WEAPON_STATE> const &);
template BSTOptional<WEAPON_STATE>::BSTOptional();
template BSTOptional<bool>::BSTOptional(BSTOptional<bool> const &);
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<PlayerAmmoCountEvent>::BSTValueEventSink();
template BSTValueEventSink<PlayerCrosshairModeEvent>::BSTValueEventSink();
template BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTValueEventSink();
template BSTValueEventSink<PlayerWeaponReloadEvent>::BSTValueEventSink();
template BSTValueRequestEvent<PlayerAmmoCountEvent>::BSTValueRequestEvent(BSTValueEventSink<PlayerAmmoCountEvent> &);
template BSTValueRequestEvent<PlayerCrosshairModeEvent>::BSTValueRequestEvent(BSTValueEventSink<PlayerCrosshairModeEvent> &);
template BSTValueRequestEvent<PlayerSetWeaponStateEvent>::BSTValueRequestEvent(BSTValueEventSink<PlayerSetWeaponStateEvent> &);
template BSTValueRequestEvent<PlayerWeaponReloadEvent>::BSTValueRequestEvent(BSTValueEventSink<PlayerWeaponReloadEvent> &);
template BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template FixedLengthMemoryManagementPol<char, 64>::FixedLengthMemoryManagementPol();
template BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData const &);
template BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData::BSTEventValueData();
template BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData const &);
template BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData::BSTEventValueData();
template BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData const &);
template BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData::BSTEventValueData();
template BSTValueEventSink<PlayerWeaponReloadEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<PlayerWeaponReloadEvent>::BSTEventValueData const &);
template BSTValueEventSink<PlayerWeaponReloadEvent>::BSTEventValueData::BSTEventValueData();
template BSStringT<char, 64, ::FixedLengthMemoryManagementPol>::~BSStringT();
template BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>::~BSTArrayIterator();
template BSTEventSink<HUDExplosiveAmmoCounterData>::~BSTEventSink();
template BSTEventSink<PlayerAmmoCountEvent>::~BSTEventSink();
template BSTEventSink<PlayerCrosshairModeEvent>::~BSTEventSink();
template BSTEventSink<PlayerSetWeaponStateEvent>::~BSTEventSink();
template BSTEventSink<PlayerWeaponReloadEvent>::~BSTEventSink();
template BSTEventSource<HUDExplosiveAmmoCounterData>::~BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>::~BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>::~BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>::~BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>::~BSTEventSource();
template BSTEventSource<PlayerAmmoCountEvent>::~BSTEventSource();
template BSTEventSource<PlayerCrosshairModeEvent>::~BSTEventSource();
template BSTEventSource<PlayerSetWeaponStateEvent>::~BSTEventSource();
template BSTEventSource<PlayerWeaponReloadEvent>::~BSTEventSource();
template BSTOptional<unsigned int>::~BSTOptional();
template BSTOptional<PlayerAmmoCounts>::~BSTOptional();
template BSTOptional<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::~BSTOptional();
template BSTOptional<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::~BSTOptional();
template BSTOptional<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::~BSTOptional();
template BSTOptional<CrosshairMode>::~BSTOptional();
template BSTOptional<WEAPON_STATE>::~BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<PlayerAmmoCountEvent>::~BSTValueEventSink();
template BSTValueEventSink<PlayerCrosshairModeEvent>::~BSTValueEventSink();
template BSTValueEventSink<PlayerSetWeaponStateEvent>::~BSTValueEventSink();
template BSTValueEventSink<PlayerWeaponReloadEvent>::~BSTValueEventSink();
template BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>::~EventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>::~EventSource();
template BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>::~EventSource();
template BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>::~EventSource();
template BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>::~EventSource();
template FixedLengthMemoryManagementPol<char, 64>::~FixedLengthMemoryManagementPol();
template BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData::~BSTEventValueData();
template BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData::~BSTEventValueData();
template BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData::~BSTEventValueData();
template BSTValueEventSink<PlayerWeaponReloadEvent>::BSTEventValueData::~BSTEventValueData();
template BSTOptional<PlayerAmmoCounts> & BSTOptional<PlayerAmmoCounts>::operator=(BSTOptional<PlayerAmmoCounts> const &);
template BSTOptional<CrosshairMode> & BSTOptional<CrosshairMode>::operator=(BSTOptional<CrosshairMode> const &);
template BSTOptional<WEAPON_STATE> & BSTOptional<WEAPON_STATE>::operator=(BSTOptional<WEAPON_STATE> const &);
template BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData & BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData::operator=(BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData const &);
template BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData & BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData::operator=(BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData const &);
template BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData & BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData::operator=(BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData const &);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *> const &) const;
template BSTEventSink<HUDExplosiveAmmoCounterData> *const & BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<PlayerAmmoCountEvent> *const & BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<PlayerCrosshairModeEvent> *const & BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<PlayerSetWeaponStateEvent> *const & BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<PlayerWeaponReloadEvent> *const & BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<BSStringT<char, 64, ::FixedLengthMemoryManagementPol>, char const *>;
template BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>::operator*() const;
template BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>::operator*() const;
template BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>::operator*() const;
template BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTEventSink<HUDExplosiveAmmoCounterData> *>::operator()(BSTEventSink<HUDExplosiveAmmoCounterData> *const &, BSTEventSink<HUDExplosiveAmmoCounterData> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *const &, BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *const &, BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *const &, BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *const &, BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<PlayerAmmoCountEvent> *, BSTEventSink<PlayerAmmoCountEvent> *>::operator()(BSTEventSink<PlayerAmmoCountEvent> *const &, BSTEventSink<PlayerAmmoCountEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<PlayerCrosshairModeEvent> *, BSTEventSink<PlayerCrosshairModeEvent> *>::operator()(BSTEventSink<PlayerCrosshairModeEvent> *const &, BSTEventSink<PlayerCrosshairModeEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTEventSink<PlayerSetWeaponStateEvent> *>::operator()(BSTEventSink<PlayerSetWeaponStateEvent> *const &, BSTEventSink<PlayerSetWeaponStateEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<PlayerWeaponReloadEvent> *, BSTEventSink<PlayerWeaponReloadEvent> *>::operator()(BSTEventSink<PlayerWeaponReloadEvent> *const &, BSTEventSink<PlayerWeaponReloadEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator>::Add(BSTEventSink<HUDExplosiveAmmoCounterData> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PlayerAmmoCountEvent> *const &);
template unsigned int BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PlayerCrosshairModeEvent> *const &);
template unsigned int BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PlayerSetWeaponStateEvent> *const &);
template unsigned int BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PlayerWeaponReloadEvent> *const &);
template unsigned int BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned __int64 FixedLengthMemoryManagementPol<char, 64>::Allocate(unsigned __int64, char *&);
template void BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<unsigned int>::ClearValue();
template void BSTOptional<PlayerAmmoCounts>::ClearValue();
template void BSTOptional<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::ClearValue();
template void BSTOptional<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::ClearValue();
template void BSTOptional<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::ClearValue();
template void BSTOptional<CrosshairMode>::ClearValue();
template void BSTOptional<WEAPON_STATE>::ClearValue();
template BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData BSTValueEventSink<PlayerAmmoCountEvent>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData BSTValueEventSink<PlayerCrosshairModeEvent>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData BSTValueEventSink<PlayerSetWeaponStateEvent>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<PlayerWeaponReloadEvent>::BSTEventValueData BSTValueEventSink<PlayerWeaponReloadEvent>::CopyEventData(CopyEventDataAction);
template void BSStringT<char, 64, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void BSTOptional<unsigned int>::Create(unsigned int &&);
template void BSTOptional<unsigned int>::Create(unsigned int const &);
template void BSTOptional<PlayerAmmoCounts>::Create(PlayerAmmoCounts const &);
template void BSTOptional<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::Create(BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData &&);
template void BSTOptional<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::Create(BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData &&);
template void BSTOptional<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::Create(BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData &&);
template void BSTOptional<CrosshairMode>::Create(CrosshairMode const &);
template void BSTOptional<WEAPON_STATE>::Create(WEAPON_STATE const &);
template void FixedLengthMemoryManagementPol<char, 64>::Deallocate(char *&);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>::Destroy(BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>::Destroy(BSTGlobalEvent::EventSource<PlayerAmmoCountEvent> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>::Destroy(BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>::Destroy(BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>::Destroy(BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent> *);
template void BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<unsigned int>::DestructValue();
template void BSTOptional<PlayerAmmoCounts>::DestructValue();
template void BSTOptional<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::DestructValue();
template void BSTOptional<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::DestructValue();
template void BSTOptional<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::DestructValue();
template void BSTOptional<CrosshairMode>::DestructValue();
template void BSTOptional<WEAPON_STATE>::DestructValue();
template void BSStringT<char, 64, ::FixedLengthMemoryManagementPol>::Init();
template bool BSTOptional<unsigned int>::IsEqualValue(unsigned int const &) const;
template bool BSTOptional<CrosshairMode>::IsEqualValue(CrosshairMode const &) const;
template bool BSTOptional<WEAPON_STATE>::IsEqualValue(WEAPON_STATE const &) const;
template struct Emit<bool (*)(CrosshairMode), &IsWeaponReticle>;
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>::Notify(BSTValueRequestEvent<PlayerAmmoCountEvent> const &);
template void BSTEventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>::Notify(BSTValueRequestEvent<PlayerCrosshairModeEvent> const &);
template void BSTEventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>::Notify(BSTValueRequestEvent<PlayerSetWeaponStateEvent> const &);
template void BSTEventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>::Notify(BSTValueRequestEvent<PlayerWeaponReloadEvent> const &);
template void BSTOptional<unsigned int>::OnCreated();
template void BSTOptional<PlayerAmmoCounts>::OnCreated();
template void BSTOptional<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::OnCreated();
template void BSTOptional<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::OnCreated();
template void BSTOptional<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::OnCreated();
template void BSTOptional<CrosshairMode>::OnCreated();
template void BSTOptional<WEAPON_STATE>::OnCreated();
template void BSTOptional<unsigned int>::OnDestructed();
template void BSTOptional<PlayerAmmoCounts>::OnDestructed();
template void BSTOptional<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::OnDestructed();
template void BSTOptional<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::OnDestructed();
template void BSTOptional<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::OnDestructed();
template void BSTOptional<CrosshairMode>::OnDestructed();
template void BSTOptional<WEAPON_STATE>::OnDestructed();
template void BSTValueEventSink<PlayerAmmoCountEvent>::OnEventReceived(BSTOptional<PlayerAmmoCounts> const &);
template void BSTValueEventSink<PlayerCrosshairModeEvent>::OnEventReceived(BSTOptional<CrosshairMode> const &);
template void BSTValueEventSink<PlayerSetWeaponStateEvent>::OnEventReceived(BSTOptional<WEAPON_STATE> const &);
template void BSTValueEventSink<PlayerWeaponReloadEvent>::OnEventReceived(BSTOptional<bool> const &);
template BSEventNotifyControl BSTValueEventSink<PlayerAmmoCountEvent>::ProcessEvent(PlayerAmmoCountEvent const &, BSTEventSource<PlayerAmmoCountEvent> *);
template BSEventNotifyControl BSTValueEventSink<PlayerCrosshairModeEvent>::ProcessEvent(PlayerCrosshairModeEvent const &, BSTEventSource<PlayerCrosshairModeEvent> *);
template BSEventNotifyControl BSTValueEventSink<PlayerSetWeaponStateEvent>::ProcessEvent(PlayerSetWeaponStateEvent const &, BSTEventSource<PlayerSetWeaponStateEvent> *);
template BSEventNotifyControl BSTValueEventSink<PlayerWeaponReloadEvent>::ProcessEvent(PlayerWeaponReloadEvent const &, BSTEventSource<PlayerWeaponReloadEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTOptional<unsigned int>::QBuffer();
template void const * BSTOptional<unsigned int>::QBuffer() const;
template void * BSTOptional<PlayerAmmoCounts>::QBuffer();
template void const * BSTOptional<PlayerAmmoCounts>::QBuffer() const;
template void * BSTOptional<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::QBuffer();
template void * BSTOptional<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::QBuffer();
template void * BSTOptional<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::QBuffer();
template void * BSTOptional<CrosshairMode>::QBuffer();
template void const * BSTOptional<CrosshairMode>::QBuffer() const;
template void * BSTOptional<WEAPON_STATE>::QBuffer();
template void const * BSTOptional<WEAPON_STATE>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>::QBuffer();
template bool BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData::QEventReceived() const;
template bool BSTValueEventSink<PlayerWeaponReloadEvent>::BSTEventValueData::QEventReceived() const;
template BSTOptional<PlayerAmmoCounts> const & BSTValueEvent<PlayerAmmoCounts>::QEventValue() const;
template BSTOptional<CrosshairMode> const & BSTValueEvent<CrosshairMode>::QEventValue() const;
template BSTOptional<WEAPON_STATE> const & BSTValueEvent<WEAPON_STATE>::QEventValue() const;
template bool BSTOptional<unsigned int>::QHasValue() const;
template bool BSTOptional<PlayerAmmoCounts>::QHasValue() const;
template bool BSTOptional<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::QHasValue() const;
template bool BSTOptional<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::QHasValue() const;
template bool BSTOptional<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::QHasValue() const;
template bool BSTOptional<CrosshairMode>::QHasValue() const;
template bool BSTOptional<WEAPON_STATE>::QHasValue() const;
template bool BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData::QHasValue() const;
template bool BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData::QHasValue() const;
template bool BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData> & BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<PlayerAmmoCountEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<PlayerAmmoCountEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<PlayerAmmoCountEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>>>::QInstancePtr();
template unsigned __int64 BSStringT<char, 64, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 64, ::FixedLengthMemoryManagementPol>::QString() const;
template unsigned int & BSTOptional<unsigned int>::QValue();
template unsigned int const & BSTOptional<unsigned int>::QValue() const;
template PlayerAmmoCounts & BSTOptional<PlayerAmmoCounts>::QValue();
template PlayerAmmoCounts const & BSTOptional<PlayerAmmoCounts>::QValue() const;
template BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData & BSTOptional<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::QValue();
template BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData & BSTOptional<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::QValue();
template BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData & BSTOptional<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::QValue();
template CrosshairMode & BSTOptional<CrosshairMode>::QValue();
template CrosshairMode const & BSTOptional<CrosshairMode>::QValue() const;
template WEAPON_STATE & BSTOptional<WEAPON_STATE>::QValue();
template WEAPON_STATE const & BSTOptional<WEAPON_STATE>::QValue() const;
template PlayerAmmoCounts const & BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData::QValue() const;
template CrosshairMode const & BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData::QValue() const;
template WEAPON_STATE const & BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<HUDExplosiveAmmoCounterData>::RegisterSink(BSTEventSink<HUDExplosiveAmmoCounterData> *);
template void BSTEventSource<PlayerAmmoCountEvent>::RegisterSink(BSTEventSink<PlayerAmmoCountEvent> *);
template void BSTEventSource<PlayerCrosshairModeEvent>::RegisterSink(BSTEventSink<PlayerCrosshairModeEvent> *);
template void BSTEventSource<PlayerSetWeaponStateEvent>::RegisterSink(BSTEventSink<PlayerSetWeaponStateEvent> *);
template void BSTEventSource<PlayerWeaponReloadEvent>::RegisterSink(BSTEventSink<PlayerWeaponReloadEvent> *);
template void BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template int BSStringT<char, 64, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 64, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 64, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 64, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template void BSTOptional<unsigned int>::SetValue(unsigned int &&);
template void BSTOptional<unsigned int>::SetValue(unsigned int const &);
template void BSTOptional<PlayerAmmoCounts>::SetValue(PlayerAmmoCounts const &);
template void BSTOptional<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::SetValue(BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData &&);
template void BSTOptional<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::SetValue(BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData &&);
template void BSTOptional<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::SetValue(BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData &&);
template void BSTOptional<CrosshairMode>::SetValue(CrosshairMode const &);
template void BSTOptional<WEAPON_STATE>::SetValue(WEAPON_STATE const &);
template void BSTOptional<bool>::SetValue(bool &&);
template bool BSTOptional<unsigned int>::SetValueIfDifferent(unsigned int const &);
template bool BSTOptional<CrosshairMode>::SetValueIfDifferent(CrosshairMode const &);
template bool BSTOptional<WEAPON_STATE>::SetValueIfDifferent(WEAPON_STATE const &);
template void BSTEventSource<HUDExplosiveAmmoCounterData>::UnregisterSink(BSTEventSink<HUDExplosiveAmmoCounterData> *);
template void BSTEventSource<PlayerAmmoCountEvent>::UnregisterSink(BSTEventSink<PlayerAmmoCountEvent> *);
template void BSTEventSource<PlayerCrosshairModeEvent>::UnregisterSink(BSTEventSink<PlayerCrosshairModeEvent> *);
template void BSTEventSource<PlayerSetWeaponStateEvent>::UnregisterSink(BSTEventSink<PlayerSetWeaponStateEvent> *);
template void BSTEventSource<PlayerWeaponReloadEvent>::UnregisterSink(BSTEventSink<PlayerWeaponReloadEvent> *);
template int BSStringT<char, 64, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template nsUIDebug::DebugStringMaker<unsigned int> nsUIDebug::ConstructDebugStringMaker<unsigned int>(unsigned int const &);
template nsUIDebug::DebugStringMaker<PlayerAmmoCounts> nsUIDebug::ConstructDebugStringMaker<PlayerAmmoCounts>(PlayerAmmoCounts const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData> nsUIDebug::ConstructDebugStringMaker<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>(BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData> nsUIDebug::ConstructDebugStringMaker<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>(BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData> nsUIDebug::ConstructDebugStringMaker<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>(BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<CrosshairMode> nsUIDebug::ConstructDebugStringMaker<CrosshairMode>(CrosshairMode const &);
template nsUIDebug::DebugStringMaker<WEAPON_STATE> nsUIDebug::ConstructDebugStringMaker<WEAPON_STATE>(WEAPON_STATE const &);
#ifndef BETAVERSION
template void BSTGlobalEvent::Notify<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>>(nsUIDebug::OverlayEventT<HUDAmmoCountOverlay> const &);
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *>::BSTArrayConstIterator(BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *const *);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *>::BSTArrayIterator(BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> **);
#endif
template nsUIDebug::DebugStringMaker<unsigned int>::DebugStringMaker(unsigned int const &);
template nsUIDebug::DebugStringMaker<PlayerAmmoCounts>::DebugStringMaker(PlayerAmmoCounts const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::DebugStringMaker(BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::DebugStringMaker(BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::DebugStringMaker(BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<CrosshairMode>::DebugStringMaker(CrosshairMode const &);
template nsUIDebug::DebugStringMaker<WEAPON_STATE>::DebugStringMaker(WEAPON_STATE const &);
#ifndef BETAVERSION
template nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>::OverlayEventT(BSTObjectArena<BSStaticStringT<384>, BSTObjectArenaHeapAlloc, 64> const &);
#endif
#ifndef BETAVERSION
template nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>>::UIDebugLoggerT();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *>::~BSTArrayConstIterator();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *>::~BSTArrayIterator();
#endif
template nsUIDebug::DebugStringMaker<unsigned int>::~DebugStringMaker();
template nsUIDebug::DebugStringMaker<PlayerAmmoCounts>::~DebugStringMaker();
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::~DebugStringMaker();
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::~DebugStringMaker();
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::~DebugStringMaker();
template nsUIDebug::DebugStringMaker<CrosshairMode>::~DebugStringMaker();
template nsUIDebug::DebugStringMaker<WEAPON_STATE>::~DebugStringMaker();
#ifndef BETAVERSION
template nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>>::~UIDebugLoggerT();
#endif
#ifndef BETAVERSION
template bool BSTArrayConstIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *> const &) const;
#endif
#ifndef BETAVERSION
template BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *& BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *>::operator*() const;
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *> & BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *>::operator++();
#endif
#ifndef BETAVERSION
template void nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>>::ClearLogStrings();
#endif
#ifndef BETAVERSION
template void BSTEventSource<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>>::Notify(nsUIDebug::OverlayEventT<HUDAmmoCountOverlay> const &);
#endif
#ifndef BETAVERSION
template void nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>>::SendDebugLogEvent();
#endif
template void nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData>::ValueToString(BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData const &);
template void nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData>::ValueToString(BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData const &);
template void nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData>::ValueToString(BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData const &);
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *> BSTArray<BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *, BSTArrayHeapAllocator>::begin();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *> BSTArray<BSTEventSink<nsUIDebug::OverlayEventT<HUDAmmoCountOverlay>> *, BSTArrayHeapAllocator>::end();
#endif
#endif
