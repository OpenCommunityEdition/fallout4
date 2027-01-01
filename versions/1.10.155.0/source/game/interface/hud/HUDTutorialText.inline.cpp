// The inline functions and templates of headers that the original's compiler wrote out for HUDTutorialText.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudevents.h"

template void BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDTutorialTextEvent>>(BSTValueRequestEvent<HUDTutorialTextEvent> const &);
template void BSTGlobalEvent::RegisterSink<HUDTutorialTextEvent>(BSTEventSink<HUDTutorialTextEvent> *);
template void BSTGlobalEvent::UnregisterSink<HUDTutorialTextEvent>(BSTEventSink<HUDTutorialTextEvent> *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> **);
template BSTEventSink<HUDTutorialTextEvent>::BSTEventSink();
template BSTValueEventSink<HUDTutorialTextEvent>::BSTValueEventSink();
template BSTValueRequestEvent<HUDTutorialTextEvent>::BSTValueRequestEvent(BSTValueEventSink<HUDTutorialTextEvent> &);
template BSTValueEventSink<HUDTutorialTextEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<HUDTutorialTextEvent>::BSTEventValueData const &);
template BSTValueEventSink<HUDTutorialTextEvent>::BSTEventValueData::BSTEventValueData();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *>::~BSTArrayIterator();
template BSTEventSink<HUDTutorialTextEvent>::~BSTEventSink();
template BSTValueEventSink<HUDTutorialTextEvent>::~BSTValueEventSink();
template BSTValueEventSink<HUDTutorialTextEvent>::BSTEventValueData::~BSTEventValueData();
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *> const &) const;
template BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *>::operator++();
template BSTValueEventSink<HUDTutorialTextEvent>::BSTEventValueData BSTValueEventSink<HUDTutorialTextEvent>::CopyEventData(CopyEventDataAction);
template void BSTEventSource<BSTValueRequestEvent<HUDTutorialTextEvent>>::Notify(BSTValueRequestEvent<HUDTutorialTextEvent> const &);
template void BSTValueEventSink<HUDTutorialTextEvent>::OnEventReceived(BSTOptional<BSFixedString> const &);
template BSEventNotifyControl BSTValueEventSink<HUDTutorialTextEvent>::ProcessEvent(HUDTutorialTextEvent const &, BSTEventSource<HUDTutorialTextEvent> *);
template bool BSTValueEventSink<HUDTutorialTextEvent>::BSTEventValueData::QEventReceived() const;
template bool BSTValueEventSink<HUDTutorialTextEvent>::BSTEventValueData::QHasValue() const;
template BSFixedString const & BSTValueEventSink<HUDTutorialTextEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<HUDTutorialTextEvent>::RegisterSink(BSTEventSink<HUDTutorialTextEvent> *);
template void BSTEventSource<HUDTutorialTextEvent>::UnregisterSink(BSTEventSink<HUDTutorialTextEvent> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>> *, BSTArrayHeapAllocator>::end();
