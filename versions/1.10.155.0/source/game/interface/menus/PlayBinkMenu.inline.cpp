// The inline functions and templates of headers that the original's compiler wrote out for PlayBinkMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace nsPlayBinkMenu { struct __declspec(dllexport) InitData; }
class __declspec(dllexport) MoviePlayer;
class __declspec(dllexport) BSSystemUtility;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/imenu.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bsmovie/movieplayer.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/interface/menus/playbinkmenu.h"
#include "game/interface/menus/playbinkmenu.local.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template std::_Unique_ptr_base<UIMessage, std::default_delete<UIMessage>, 1>::_Unique_ptr_base(nsPlayBinkMenu::InitDataMessage *, std::default_delete<nsPlayBinkMenu::InitDataMessage>);
template std::default_delete<UIMessage>::default_delete(std::default_delete<nsPlayBinkMenu::InitDataMessage> const &, void **);
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::unique_ptr(std::unique_ptr<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>> &&, void **);
template void UIMessageQueue::AddMessage<nsPlayBinkMenu::InitDataMessage>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>> &);
template nsPlayBinkMenu::InitDataMessage const * BSBetaDyncast<nsPlayBinkMenu::InitDataMessage const *, IUIMessageData const *>(IUIMessageData const *);
template void BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BinkMovieStoppedPlayingEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BinkMovieStoppedPlayingEvent> *const &);
template BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BinkMovieStoppedPlayingEvent> *, ArrayEqualFunctor<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTEventSink<BinkMovieStoppedPlayingEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BinkMovieStoppedPlayingEvent> *>(BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BinkMovieStoppedPlayingEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTEventSink<BinkMovieStoppedPlayingEvent> *> const &);
template unsigned int Find<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator, BSTEventSink<BinkMovieStoppedPlayingEvent> *>(BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BinkMovieStoppedPlayingEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, ArrayEqualFunctor<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTEventSink<BinkMovieStoppedPlayingEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BinkMovieStoppedPlayingEvent> *>(BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BinkMovieStoppedPlayingEvent> *const &, ArrayEqualFunctor<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTEventSink<BinkMovieStoppedPlayingEvent> *> const &);
template bool IsInArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator, BSTEventSink<BinkMovieStoppedPlayingEvent> *>(BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BinkMovieStoppedPlayingEvent> *const &);
template void BSTGlobalEvent::RegisterSink<BinkMovieStoppedPlayingEvent>(BSTEventSink<BinkMovieStoppedPlayingEvent> *);
template void BSTGlobalEvent::UnregisterSink<BinkMovieStoppedPlayingEvent>(BSTEventSink<BinkMovieStoppedPlayingEvent> *);
template std::default_delete<nsPlayBinkMenu::InitDataMessage> && std::forward<std::default_delete<nsPlayBinkMenu::InitDataMessage>>(std::default_delete<nsPlayBinkMenu::InitDataMessage> &);
template std::unique_ptr<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>> && std::move<std::unique_ptr<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>> &>(std::unique_ptr<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>> &);
template BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTEventSource<BinkMovieStoppedPlayingEvent>::BSTEventSource();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template TMenuFactory<PlayBinkMenu, g_pPlayBinkMenuNameA>::TMenuFactory(void (*)());
template std::_Unique_ptr_base<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>, 1>::_Unique_ptr_base(nsPlayBinkMenu::InitDataMessage *);
template std::default_delete<nsPlayBinkMenu::InitDataMessage>::default_delete();
template std::unique_ptr<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>>::unique_ptr(nsPlayBinkMenu::InitDataMessage *);
template BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTEventSink<BinkMovieStoppedPlayingEvent>::~BSTEventSink();
template BSTEventSource<BinkMovieStoppedPlayingEvent>::~BSTEventSource();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>::~EventSource();
template std::unique_ptr<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>>::~unique_ptr();
template BSTEventSink<BinkMovieStoppedPlayingEvent> *const & BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template nsPlayBinkMenu::InitDataMessage & std::unique_ptr<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>>::operator*() const;
template bool ArrayEqualFunctor<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTEventSink<BinkMovieStoppedPlayingEvent> *>::operator()(BSTEventSink<BinkMovieStoppedPlayingEvent> *const &, BSTEventSink<BinkMovieStoppedPlayingEvent> *const &) const;
template void std::default_delete<nsPlayBinkMenu::InitDataMessage>::operator()(nsPlayBinkMenu::InitDataMessage *) const;
template unsigned int BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BinkMovieStoppedPlayingEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template IMenu * TMenuFactory<PlayBinkMenu, g_pPlayBinkMenuNameA>::CreateMenu(UIMessage const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>::Destroy(BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent> *);
template void BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>>>::QInstancePtr();
template void BSTEventSource<BinkMovieStoppedPlayingEvent>::RegisterSink(BSTEventSink<BinkMovieStoppedPlayingEvent> *);
template void BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BinkMovieStoppedPlayingEvent>::UnregisterSink(BSTEventSink<BinkMovieStoppedPlayingEvent> *);
template void std::unique_ptr<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>>::_Delete();
template std::default_delete<nsPlayBinkMenu::InitDataMessage> & std::_Unique_ptr_base<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>, 1>::get_deleter();
template nsPlayBinkMenu::InitDataMessage * std::unique_ptr<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>>::release();
template struct Emit<void (Movie::PlaybackSettings::*)(unsigned char, bool), &Movie::PlaybackSettings::toggleOptions>;

#ifdef BETAVERSION
template nsPlayBinkMenu::InitDataMessage & mustDerefHelper::mustDerefT<nsPlayBinkMenu::InitDataMessage>(nsPlayBinkMenu::InitDataMessage *, char const *);
template nsPlayBinkMenu::InitDataMessage const & mustDerefHelper::mustDerefT<nsPlayBinkMenu::InitDataMessage>(nsPlayBinkMenu::InitDataMessage const *, char const *);
template nsPlayBinkMenu::InitDataMessage & mustDerefHelper::mustDerefT<std::unique_ptr<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>>>(std::unique_ptr<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>> const &, char const *);
template nsPlayBinkMenu::InitDataMessage * std::unique_ptr<nsPlayBinkMenu::InitDataMessage, std::default_delete<nsPlayBinkMenu::InitDataMessage>>::get() const;
#endif
