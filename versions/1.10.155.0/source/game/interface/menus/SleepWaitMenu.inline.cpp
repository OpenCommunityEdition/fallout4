// The inline functions and templates of headers that the original's compiler wrote out for SleepWaitMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace HoursPassed { struct __declspec(dllexport) Event; }
struct __declspec(dllexport) BGSAppPausedEvent;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "game/interface/menus/sleepwaitmenu.h"
#include "shared/events/bgsapppausedevent.h"

template void BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HoursPassed::Event> *const &>(unsigned int, unsigned int, BSTEventSink<HoursPassed::Event> *const &);
template unsigned int Find<BSTEventSink<HoursPassed::Event> *, ArrayEqualFunctor<BSTEventSink<HoursPassed::Event> *, BSTEventSink<HoursPassed::Event> *>, BSTArrayHeapAllocator, BSTEventSink<HoursPassed::Event> *>(BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<HoursPassed::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<HoursPassed::Event> *, BSTEventSink<HoursPassed::Event> *> const &);
template unsigned int Find<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator, BSTEventSink<HoursPassed::Event> *>(BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<HoursPassed::Event> *const &);
template bool IsInArray<BSTEventSink<HoursPassed::Event> *, ArrayEqualFunctor<BSTEventSink<HoursPassed::Event> *, BSTEventSink<HoursPassed::Event> *>, BSTArrayHeapAllocator, BSTEventSink<HoursPassed::Event> *>(BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<HoursPassed::Event> *const &, ArrayEqualFunctor<BSTEventSink<HoursPassed::Event> *, BSTEventSink<HoursPassed::Event> *> const &);
template bool IsInArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator, BSTEventSink<HoursPassed::Event> *>(BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<HoursPassed::Event> *const &);
template void BSTGlobalEvent::RegisterSink<BGSAppPausedEvent>(BSTEventSink<BGSAppPausedEvent> *);
template void BSTGlobalEvent::UnregisterSink<BGSAppPausedEvent>(BSTEventSink<BGSAppPausedEvent> *);
template BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<HoursPassed::Event> *>::BSTArrayConstIterator(BSTEventSink<HoursPassed::Event> *const *);
template BSTArrayIterator<BSTEventSink<HoursPassed::Event> *>::BSTArrayIterator(BSTEventSink<HoursPassed::Event> **);
template BSTEventSource<HoursPassed::Event>::BSTEventSource<HoursPassed::Event>();
template BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<HoursPassed::Event> *>::~BSTArrayConstIterator<BSTEventSink<HoursPassed::Event> *>();
template BSTArrayIterator<BSTEventSink<HoursPassed::Event> *>::~BSTArrayIterator<BSTEventSink<HoursPassed::Event> *>();
template BSTEventSink<BGSAppPausedEvent>::~BSTEventSink<BGSAppPausedEvent>();
template bool BSTArrayConstIterator<BSTEventSink<HoursPassed::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HoursPassed::Event> *> const &) const;
template BSTEventSink<HoursPassed::Event> *const & BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<HoursPassed::Event> *& BSTArrayIterator<BSTEventSink<HoursPassed::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<HoursPassed::Event> *> & BSTArrayIterator<BSTEventSink<HoursPassed::Event> *>::operator++();
template unsigned int BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<HoursPassed::Event> *const &);
template unsigned int BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTEventSource<HoursPassed::Event>::Notify(HoursPassed::Event const &);
template void BSTEventSource<BGSAppPausedEvent>::RegisterSink(BSTEventSink<BGSAppPausedEvent> *);
template void BSTEventSource<HoursPassed::Event>::RegisterSink(BSTEventSink<HoursPassed::Event> *);
template void BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BGSAppPausedEvent>::UnregisterSink(BSTEventSink<BGSAppPausedEvent> *);
template void BSTEventSource<HoursPassed::Event>::UnregisterSink(BSTEventSink<HoursPassed::Event> *);
template BSTArrayIterator<BSTEventSink<HoursPassed::Event> *> BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<HoursPassed::Event> *> BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::end();
