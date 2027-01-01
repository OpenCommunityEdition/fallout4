// The inline functions and templates of headers that the original's compiler wrote out for ButtonBarMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMenu;
class __declspec(dllexport) ButtonHintBar;

#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/imenu.h"
#include "game/interface/components/buttonhintbar.h"
#include "game/interface/hud/hudevents.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

template void BSTGlobalEvent::Notify<BSTValueRequestEvent<SaveLoadMessageStringEvent>>(BSTValueRequestEvent<SaveLoadMessageStringEvent> const &);
template void BSTGlobalEvent::RegisterSink<SaveLoadMessageStringEvent>(BSTEventSink<SaveLoadMessageStringEvent> *);
template void BSTGlobalEvent::UnregisterSink<SaveLoadMessageStringEvent>(BSTEventSink<SaveLoadMessageStringEvent> *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> **);
template BSTEventSink<SaveLoadMessageStringEvent>::BSTEventSink<SaveLoadMessageStringEvent>();
template BSTOptional<SaveLoadMessageStringData>::BSTOptional(BSTOptional<SaveLoadMessageStringData> const &);
template BSTValueEventSink<SaveLoadMessageStringEvent>::BSTValueEventSink<SaveLoadMessageStringEvent>();
template BSTValueRequestEvent<SaveLoadMessageStringEvent>::BSTValueRequestEvent(BSTValueEventSink<SaveLoadMessageStringEvent> &);
template BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData const &);
template BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::BSTEventValueData();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::~BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::~BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>();
template BSTEventSink<SaveLoadMessageStringEvent>::~BSTEventSink<SaveLoadMessageStringEvent>();
template BSTValueEventSink<SaveLoadMessageStringEvent>::~BSTValueEventSink<SaveLoadMessageStringEvent>();
template BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::~BSTEventValueData();
template BSTOptional<SaveLoadMessageStringData> & BSTOptional<SaveLoadMessageStringData>::operator=(BSTOptional<SaveLoadMessageStringData> const &);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *> const &) const;
template BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::operator*() const;
template ButtonHintBar & std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *>::operator++();
template Scaleform::GFx::Movie * Scaleform::Ptr<Scaleform::GFx::Movie>::GetPtr() const;
template void BSTEventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent>>::Notify(BSTValueRequestEvent<SaveLoadMessageStringEvent> const &);
template void BSTValueEventSink<SaveLoadMessageStringEvent>::OnEventReceived(BSTOptional<SaveLoadMessageStringData> const &);
template BSEventNotifyControl BSTValueEventSink<SaveLoadMessageStringEvent>::ProcessEvent(SaveLoadMessageStringEvent const &, BSTEventSource<SaveLoadMessageStringEvent> *);
template void const * BSTOptional<SaveLoadMessageStringData>::QBuffer() const;
template bool BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::QEventReceived() const;
template BSTOptional<SaveLoadMessageStringData> const & BSTValueEvent<SaveLoadMessageStringData>::QEventValue() const;
template bool BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::QHasValue() const;
template SaveLoadMessageStringData const & BSTOptional<SaveLoadMessageStringData>::QValue() const;
template SaveLoadMessageStringData const & BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<SaveLoadMessageStringEvent>::RegisterSink(BSTEventSink<SaveLoadMessageStringEvent> *);
template void BSTEventSource<SaveLoadMessageStringEvent>::UnregisterSink(BSTEventSink<SaveLoadMessageStringEvent> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>> *, BSTArrayHeapAllocator>::end();
