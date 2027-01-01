// The inline functions and templates of headers that the original's compiler wrote out for HUDPerkVaultBoy.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ShowingPerkVaultBoyState;
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
class __declspec(dllexport) HUDComponentBase;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudperkvaultboy.h"
#include "scaleform/gfx/gfx_player.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template unsigned int BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::Add<BSTFunction<HUDPerkVaultBoy> *>(BSTFunction<HUDPerkVaultBoy> *);
template void UsesBSGFXFunctionHandler::AddFunction<HUDPerkVaultBoy>(HUDPerkVaultBoy &, void (HUDPerkVaultBoy::*)(Scaleform::GFx::FunctionHandler::Params const &), BSFixedStringCS const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *const &);
template void BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *const &>(unsigned int, unsigned int, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *const &);
template void BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ShowingPerkVaultBoyState> *const &>(unsigned int, unsigned int, BSTEventSink<ShowingPerkVaultBoyState> *const &);
template void BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::ConstructItems<BSTFunction<HUDPerkVaultBoy> *>(unsigned int, unsigned int, BSTFunction<HUDPerkVaultBoy> *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *const &);
template unsigned int Find<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *>(BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *> const &);
template unsigned int Find<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *>(BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *const &);
template unsigned int Find<BSTEventSink<ShowingPerkVaultBoyState> *, ArrayEqualFunctor<BSTEventSink<ShowingPerkVaultBoyState> *, BSTEventSink<ShowingPerkVaultBoyState> *>, BSTArrayHeapAllocator, BSTEventSink<ShowingPerkVaultBoyState> *>(BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowingPerkVaultBoyState> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ShowingPerkVaultBoyState> *, BSTEventSink<ShowingPerkVaultBoyState> *> const &);
template unsigned int Find<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator, BSTEventSink<ShowingPerkVaultBoyState> *>(BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowingPerkVaultBoyState> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *const &);
template bool IsInArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *>(BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *const &, ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *> const &);
template bool IsInArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *>(BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *const &);
template bool IsInArray<BSTEventSink<ShowingPerkVaultBoyState> *, ArrayEqualFunctor<BSTEventSink<ShowingPerkVaultBoyState> *, BSTEventSink<ShowingPerkVaultBoyState> *>, BSTArrayHeapAllocator, BSTEventSink<ShowingPerkVaultBoyState> *>(BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowingPerkVaultBoyState> *const &, ArrayEqualFunctor<BSTEventSink<ShowingPerkVaultBoyState> *, BSTEventSink<ShowingPerkVaultBoyState> *> const &);
template bool IsInArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator, BSTEventSink<ShowingPerkVaultBoyState> *>(BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowingPerkVaultBoyState> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>(BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> const &);
template void BSTGlobalEvent::Notify<ShowingPerkVaultBoyState>(ShowingPerkVaultBoyState const &);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>(BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *);
template void BSTGlobalEvent::RegisterSink<HUDPerkVaultBoySwfDisplayEvent>(BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>(BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *);
template void BSTGlobalEvent::UnregisterSink<HUDPerkVaultBoySwfDisplayEvent>(BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *);
template BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<ShowingPerkVaultBoyState> *>::BSTArrayConstIterator(BSTEventSink<ShowingPerkVaultBoyState> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> **);
template BSTArrayIterator<BSTEventSink<ShowingPerkVaultBoyState> *>::BSTArrayIterator(BSTEventSink<ShowingPerkVaultBoyState> **);
template BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>::BSTEventSink();
template BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>::BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>::BSTEventSource();
template BSTEventSource<HUDPerkVaultBoySwfDisplayEvent>::BSTEventSource();
template BSTEventSource<ShowingPerkVaultBoyState>::BSTEventSource();
template BSTFunction<HUDPerkVaultBoy>::BSTFunction(HUDPerkVaultBoy &, void (HUDPerkVaultBoy::*)(Scaleform::GFx::FunctionHandler::Params const &), BSFixedStringCS const &, Scaleform::GFx::Value const &);
template BSTOptional<HUDPerkVaultBoyData>::BSTOptional(BSTOptional<HUDPerkVaultBoyData> const &);
template BSTOptional<HUDPerkVaultBoyData>::BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTValueEventSink();
template BSTValueEventSource<ShowingPerkVaultBoyState>::BSTValueEventSource(bool const &);
template BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>::BSTValueRequestEvent(BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData const &);
template BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<ShowingPerkVaultBoyState> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<ShowingPerkVaultBoyState> *>::~BSTArrayIterator();
template BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>::~BSTEventSink();
template BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>::~BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>::~BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>::~BSTEventSource();
template BSTEventSource<HUDPerkVaultBoySwfDisplayEvent>::~BSTEventSource();
template BSTEventSource<ShowingPerkVaultBoyState>::~BSTEventSource();
template BSTFunction<HUDPerkVaultBoy>::~BSTFunction();
template BSTOptional<HUDPerkVaultBoyData>::~BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::~BSTValueEventSink();
template BSTValueEventSource<ShowingPerkVaultBoyState>::~BSTValueEventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>::~EventSource();
template BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>::~EventSource();
template BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>::~EventSource();
template BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData::~BSTEventValueData();
template BSTOptional<HUDPerkVaultBoyData> & BSTOptional<HUDPerkVaultBoyData>::operator=(BSTOptional<HUDPerkVaultBoyData> const &);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<ShowingPerkVaultBoyState> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ShowingPerkVaultBoyState> *> const &) const;
template BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *const & BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ShowingPerkVaultBoyState> *const & BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>::operator*() const;
template BSTEventSink<ShowingPerkVaultBoyState> *& BSTArrayIterator<BSTEventSink<ShowingPerkVaultBoyState> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<ShowingPerkVaultBoyState> *> & BSTArrayIterator<BSTEventSink<ShowingPerkVaultBoyState> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *const &, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *>::operator()(BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *const &, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *>::operator()(BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *const &, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<ShowingPerkVaultBoyState> *, BSTEventSink<ShowingPerkVaultBoyState> *>::operator()(BSTEventSink<ShowingPerkVaultBoyState> *const &, BSTEventSink<ShowingPerkVaultBoyState> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *const &);
template unsigned int BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *const &);
template unsigned int BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ShowingPerkVaultBoyState> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTValueEventSource<ShowingPerkVaultBoyState>::BroadcastEvent();
template void BSTFunction<HUDPerkVaultBoy>::CallFlashFunction(Scaleform::GFx::FunctionHandler::Params const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<HUDPerkVaultBoyData>::ClearValue();
template void BSTValueEventSource<ShowingPerkVaultBoyState>::ClearValue();
template BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::CopyEventData() const;
template void BSTOptional<HUDPerkVaultBoyData>::Create(HUDPerkVaultBoyData const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>::Destroy(BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>::Destroy(BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<HUDPerkVaultBoyData>::DestructValue();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>>>::KillSDM();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>::Notify(BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> const &);
template void BSTEventSource<ShowingPerkVaultBoyState>::Notify(ShowingPerkVaultBoyState const &);
template void BSTOptional<HUDPerkVaultBoyData>::OnCreated();
template void BSTOptional<HUDPerkVaultBoyData>::OnDestructed();
template void BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::OnEventReceived(BSTOptional<HUDPerkVaultBoyData> const &);
template BSEventNotifyControl BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::ProcessEvent(HUDPerkVaultBoySwfDisplayEvent const &, BSTEventSource<HUDPerkVaultBoySwfDisplayEvent> *);
template BSEventNotifyControl BSTValueEventSource<ShowingPerkVaultBoyState>::ProcessEvent(BSTValueRequestEvent<ShowingPerkVaultBoyState> const &, BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTOptional<HUDPerkVaultBoyData>::QBuffer();
template void const * BSTOptional<HUDPerkVaultBoyData>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>::QBuffer();
template bool BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData::QEventReceived() const;
template BSTOptional<HUDPerkVaultBoyData> const & BSTValueEvent<HUDPerkVaultBoyData>::QEventValue() const;
template bool BSTOptional<HUDPerkVaultBoyData>::QHasValue() const;
template bool BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>>>::QInstance();
template BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>>>::QInstancePtr();
template HUDPerkVaultBoyData & BSTOptional<HUDPerkVaultBoyData>::QValue();
template HUDPerkVaultBoyData const & BSTOptional<HUDPerkVaultBoyData>::QValue() const;
template HUDPerkVaultBoyData const & BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *);
template void BSTEventSource<HUDPerkVaultBoySwfDisplayEvent>::RegisterSink(BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTOptional<HUDPerkVaultBoyData>::SetValue(HUDPerkVaultBoyData const &);
template void BSTValueEventSource<ShowingPerkVaultBoyState>::SetValue(bool const &);
template void BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>> *);
template void BSTEventSource<HUDPerkVaultBoySwfDisplayEvent>::UnregisterSink(BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ShowingPerkVaultBoyState> *> BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<ShowingPerkVaultBoyState> *> BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template HUDPerkVaultBoy & mustDerefHelper::mustDerefT<HUDPerkVaultBoy>(HUDPerkVaultBoy *, char const *);
template bool const & BSTValueEventSource<ShowingPerkVaultBoyState>::QValue() const;
#endif
