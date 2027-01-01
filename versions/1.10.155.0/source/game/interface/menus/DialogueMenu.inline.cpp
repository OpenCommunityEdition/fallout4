// The inline functions and templates of headers that the original's compiler wrote out for DialogueMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ShowingDialogueSpeechChallengeAnim;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/imenu.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/dialoguemenu.h"
#include "game/interface/uimessagedata.h"

template DialogueMenuUtils::DialogueMessageData * BSBetaDyncast<DialogueMenuUtils::DialogueMessageData *, IUIMessageData *>(IUIMessageData *);
template void BSTGlobalEvent::Notify<ShowingDialogueSpeechChallengeAnim>(ShowingDialogueSpeechChallengeAnim const &);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>(BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>(BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>> *);
template BSTArrayConstIterator<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *>::BSTArrayConstIterator(BSTEventSink<ShowingDialogueSpeechChallengeAnim> *const *);
template BSTArrayIterator<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *>::BSTArrayIterator(BSTEventSink<ShowingDialogueSpeechChallengeAnim> **);
template BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>::BSTEventSink();
template BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::BSTValueEventSource(bool const &);
template TMenuFactory<DialogueMenu, g_pDialogueMenuNameA>::TMenuFactory(void (*)());
template BSTArrayConstIterator<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *>::~BSTArrayIterator();
template BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>::~BSTEventSink();
template BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::~BSTValueEventSource();
template bool BSTArrayConstIterator<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *> const &) const;
template BSTEventSink<ShowingDialogueSpeechChallengeAnim> *& BSTArrayIterator<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *> & BSTArrayIterator<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *>::operator++();
template void BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::BroadcastEvent();
template void BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::ClearValue();
template IMenu * TMenuFactory<DialogueMenu, g_pDialogueMenuNameA>::CreateMenu(UIMessage const &);
template void BSTEventSource<ShowingDialogueSpeechChallengeAnim>::Notify(ShowingDialogueSpeechChallengeAnim const &);
template BSEventNotifyControl BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::ProcessEvent(BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> const &, BSTEventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>> *);
template void BSTEventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>> *);
template void BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::SetValue(bool const &);
template bool BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::SetValueIfDifferent(bool const &);
template void BSTEventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>> *);
template BSTArrayIterator<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *> BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *> BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template bool const & BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::QValue() const;
#endif
