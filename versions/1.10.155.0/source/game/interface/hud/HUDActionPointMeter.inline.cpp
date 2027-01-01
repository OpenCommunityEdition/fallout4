// The inline functions and templates of headers that the original's compiler wrote out for HUDActionPointMeter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
class __declspec(dllexport) HUDDataBase;
class __declspec(dllexport) HUDComponentBase;
class __declspec(dllexport) HUDMeter;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmeterbase.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/menus/hudmenu.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<MeleeAttackJustReleasedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<MeleeAttackJustReleasedEvent> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *const &);
template void BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ShowingWideSubtitleEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ShowingWideSubtitleEvent> *const &);
template BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<MeleeAttackJustReleasedEvent> *, ArrayEqualFunctor<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTEventSink<MeleeAttackJustReleasedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<MeleeAttackJustReleasedEvent> *>(BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MeleeAttackJustReleasedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTEventSink<MeleeAttackJustReleasedEvent> *> const &);
template unsigned int Find<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator, BSTEventSink<MeleeAttackJustReleasedEvent> *>(BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MeleeAttackJustReleasedEvent> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *const &);
template unsigned int Find<BSTEventSink<ShowingWideSubtitleEvent> *, ArrayEqualFunctor<BSTEventSink<ShowingWideSubtitleEvent> *, BSTEventSink<ShowingWideSubtitleEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ShowingWideSubtitleEvent> *>(BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowingWideSubtitleEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ShowingWideSubtitleEvent> *, BSTEventSink<ShowingWideSubtitleEvent> *> const &);
template unsigned int Find<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator, BSTEventSink<ShowingWideSubtitleEvent> *>(BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowingWideSubtitleEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, ArrayEqualFunctor<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTEventSink<MeleeAttackJustReleasedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<MeleeAttackJustReleasedEvent> *>(BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MeleeAttackJustReleasedEvent> *const &, ArrayEqualFunctor<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTEventSink<MeleeAttackJustReleasedEvent> *> const &);
template bool IsInArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator, BSTEventSink<MeleeAttackJustReleasedEvent> *>(BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MeleeAttackJustReleasedEvent> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *const &);
template bool IsInArray<BSTEventSink<ShowingWideSubtitleEvent> *, ArrayEqualFunctor<BSTEventSink<ShowingWideSubtitleEvent> *, BSTEventSink<ShowingWideSubtitleEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ShowingWideSubtitleEvent> *>(BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowingWideSubtitleEvent> *const &, ArrayEqualFunctor<BSTEventSink<ShowingWideSubtitleEvent> *, BSTEventSink<ShowingWideSubtitleEvent> *> const &);
template bool IsInArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator, BSTEventSink<ShowingWideSubtitleEvent> *>(BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowingWideSubtitleEvent> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<ShowingWideSubtitleEvent>>(BSTValueRequestEvent<ShowingWideSubtitleEvent> const &);
template void BSTGlobalEvent::RegisterSink<MeleeAttackJustReleasedEvent>(BSTEventSink<MeleeAttackJustReleasedEvent> *);
template void BSTGlobalEvent::RegisterSink<ShowingWideSubtitleEvent>(BSTEventSink<ShowingWideSubtitleEvent> *);
template void BSTGlobalEvent::UnregisterSink<MeleeAttackJustReleasedEvent>(BSTEventSink<MeleeAttackJustReleasedEvent> *);
template void BSTGlobalEvent::UnregisterSink<ShowingWideSubtitleEvent>(BSTEventSink<ShowingWideSubtitleEvent> *);
template BSGFxShaderFXTarget *&& std::move<BSGFxShaderFXTarget *&>(BSGFxShaderFXTarget *&);
template BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> **);
template BSTEventSink<ShowingWideSubtitleEvent>::BSTEventSink();
template BSTEventSource<MeleeAttackJustReleasedEvent>::BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>::BSTEventSource();
template BSTEventSource<ShowingWideSubtitleEvent>::BSTEventSource();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<ShowingWideSubtitleEvent>::BSTValueEventSink();
template BSTValueRequestEvent<ShowingWideSubtitleEvent>::BSTValueRequestEvent(BSTValueEventSink<ShowingWideSubtitleEvent> &);
template BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<ShowingWideSubtitleEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<HUDModeType, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>::~BSTArrayIterator();
template BSTEventSink<MeleeAttackJustReleasedEvent>::~BSTEventSink();
template BSTEventSink<ShowingWideSubtitleEvent>::~BSTEventSink();
template BSTEventSource<MeleeAttackJustReleasedEvent>::~BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>::~BSTEventSource();
template BSTEventSource<ShowingWideSubtitleEvent>::~BSTEventSource();
template BSTOptional<BSFixedStringCS>::~BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<ShowingWideSubtitleEvent>::~BSTValueEventSink();
template BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>::~EventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>::~EventSource();
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::~unique_ptr();
template BSTValueEventSink<ShowingWideSubtitleEvent>::BSTEventValueData::~BSTEventValueData();
template BSTOptional<bool> & BSTOptional<bool>::operator=(BSTOptional<bool> const &);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *> const &) const;
template BSTEventSink<MeleeAttackJustReleasedEvent> *const & BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ShowingWideSubtitleEvent> *const & BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>::operator*() const;
template BSGFxShaderFXTarget & std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTEventSink<MeleeAttackJustReleasedEvent> *>::operator()(BSTEventSink<MeleeAttackJustReleasedEvent> *const &, BSTEventSink<MeleeAttackJustReleasedEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *const &, BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<ShowingWideSubtitleEvent> *, BSTEventSink<ShowingWideSubtitleEvent> *>::operator()(BSTEventSink<ShowingWideSubtitleEvent> *const &, BSTEventSink<ShowingWideSubtitleEvent> *const &) const;
template void std::default_delete<BSGFxShaderFXTarget>::operator()(BSGFxShaderFXTarget *) const;
template unsigned int BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<MeleeAttackJustReleasedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ShowingWideSubtitleEvent> *const &);
template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add(BSGFxShaderFXTarget *&&);
template unsigned int BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<HUDModeType, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<BSFixedStringCS>::ClearValue();
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>::Destroy(BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>::Destroy(BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent> *);
template void BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<HUDModeType, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<BSFixedStringCS>::DestructValue();
template bool BSTValueEventSink<ShowingWideSubtitleEvent>::HasValueAndValueIs(bool const &) const;
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>::Notify(BSTValueRequestEvent<ShowingWideSubtitleEvent> const &);
template void BSTOptional<BSFixedStringCS>::OnDestructed();
template void BSTValueEventSink<ShowingWideSubtitleEvent>::OnEventReceived(BSTOptional<bool> const &);
template BSEventNotifyControl BSTValueEventSink<ShowingWideSubtitleEvent>::ProcessEvent(ShowingWideSubtitleEvent const &, BSTEventSource<ShowingWideSubtitleEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTOptional<BSFixedStringCS>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>::QBuffer();
template BSTOptional<bool> const & BSTValueEvent<bool>::QEventValue() const;
template bool BSTOptional<BSFixedStringCS>::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template PowerArmorGeometry & BSTSingletonSDM<PowerArmorGeometry, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>>>::QInstance();
template PowerArmorGeometry & BSTSingletonSDMBase<BSTSDMTraits<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>>>::QInstance();
template BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>>>::QInstancePtr();
template PowerArmorGeometry *& BSTSingletonSDMBase<BSTSDMTraits<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>>>::QInstancePtr();
template struct Emit<const BSTSmallArray<float, 16> & (HUDActionPointData::*)() const, &HUDActionPointData::QSegments>;
template BSFixedStringCS & BSTOptional<BSFixedStringCS>::QValue();
template void BSTEventSource<MeleeAttackJustReleasedEvent>::RegisterSink(BSTEventSink<MeleeAttackJustReleasedEvent> *);
template void BSTEventSource<ShowingWideSubtitleEvent>::RegisterSink(BSTEventSink<ShowingWideSubtitleEvent> *);
template void BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<MeleeAttackJustReleasedEvent>::UnregisterSink(BSTEventSink<MeleeAttackJustReleasedEvent> *);
template void BSTEventSource<ShowingWideSubtitleEvent>::UnregisterSink(BSTEventSink<ShowingWideSubtitleEvent> *);
template void std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::_Delete();
template BSTArrayConstIterator<float> BSTArray<float, BSTSmallArrayHeapAllocator<64>>::begin() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<float> BSTArray<float, BSTSmallArrayHeapAllocator<64>>::end() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *, BSTArrayHeapAllocator>::end();
template std::default_delete<BSGFxShaderFXTarget> & std::_Unique_ptr_base<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>, 1>::get_deleter();

#ifdef BETAVERSION
template BSGFxShaderFXTarget & mustDerefHelper::mustDerefT<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> const &, char const *);
template BSGFxShaderFXTarget & mustDerefHelper::mustDerefT<BSGFxShaderFXTarget>(BSGFxShaderFXTarget *, char const *);
template BSGFxShaderFXTarget * std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::get() const;
#endif
