// The inline functions and templates of headers that the original's compiler wrote out for ScopedHUDInventoryChangeMessageHelper.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsmallarray.h"
#include "game/interface/hud/scopedhudinventorychangemessagehelper.h"

template void BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::ConstructItems<HUDInventoryChangeMessageEvent const &>(unsigned int, unsigned int, HUDInventoryChangeMessageEvent const &);
template unsigned int Find<HUDInventoryChangeMessageEvent, bool (*)(HUDInventoryChangeMessageEvent const &, HUDInventoryChangeMessageEvent const &), BSTSmallArrayHeapAllocator<96>, HUDInventoryChangeMessageEvent>(BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>> const &, HUDInventoryChangeMessageEvent const &, unsigned int, bool (*const &)(HUDInventoryChangeMessageEvent const &, HUDInventoryChangeMessageEvent const &));
template void BSTGlobalEvent::Notify<HUDInventoryChangeMessageEvent>(HUDInventoryChangeMessageEvent const &);
template BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>();
template BSTArrayConstIterator<BSTEventSink<HUDInventoryChangeMessageEvent> *>::BSTArrayConstIterator(BSTEventSink<HUDInventoryChangeMessageEvent> *const *);
template BSTArrayConstIterator<HUDInventoryChangeMessageEvent>::BSTArrayConstIterator(HUDInventoryChangeMessageEvent const *);
template BSTArrayIterator<BSTEventSink<HUDInventoryChangeMessageEvent> *>::BSTArrayIterator(BSTEventSink<HUDInventoryChangeMessageEvent> **);
template BSTArrayIterator<HUDInventoryChangeMessageEvent>::BSTArrayIterator(HUDInventoryChangeMessageEvent *);
template BSTSmallArray<HUDInventoryChangeMessageEvent, 4>::BSTSmallArray<HUDInventoryChangeMessageEvent, 4>();
template BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::~BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>();
template BSTArrayConstIterator<BSTEventSink<HUDInventoryChangeMessageEvent> *>::~BSTArrayConstIterator<BSTEventSink<HUDInventoryChangeMessageEvent> *>();
template BSTArrayConstIterator<HUDInventoryChangeMessageEvent>::~BSTArrayConstIterator<HUDInventoryChangeMessageEvent>();
template BSTArrayIterator<BSTEventSink<HUDInventoryChangeMessageEvent> *>::~BSTArrayIterator<BSTEventSink<HUDInventoryChangeMessageEvent> *>();
template BSTArrayIterator<HUDInventoryChangeMessageEvent>::~BSTArrayIterator<HUDInventoryChangeMessageEvent>();
template bool BSTArrayConstIterator<BSTEventSink<HUDInventoryChangeMessageEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HUDInventoryChangeMessageEvent> *> const &) const;
template bool BSTArrayConstIterator<HUDInventoryChangeMessageEvent>::operator!=(BSTArrayConstIterator<HUDInventoryChangeMessageEvent> const &) const;
template HUDInventoryChangeMessageEvent & BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::operator[](unsigned int);
template HUDInventoryChangeMessageEvent const & BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::operator[](unsigned int) const;
template BSTEventSink<HUDInventoryChangeMessageEvent> *& BSTArrayIterator<BSTEventSink<HUDInventoryChangeMessageEvent> *>::operator*() const;
template HUDInventoryChangeMessageEvent & BSTArrayIterator<HUDInventoryChangeMessageEvent>::operator*() const;
template BSTArrayIterator<BSTEventSink<HUDInventoryChangeMessageEvent> *> & BSTArrayIterator<BSTEventSink<HUDInventoryChangeMessageEvent> *>::operator++();
template BSTArrayIterator<HUDInventoryChangeMessageEvent> & BSTArrayIterator<HUDInventoryChangeMessageEvent>::operator++();
template unsigned int BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::Add(HUDInventoryChangeMessageEvent const &);
template unsigned int BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::AddUninitialized();
template void BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::Clear(bool);
template void BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::DestructItems(unsigned int, unsigned int);
template void BSTEventSource<HUDInventoryChangeMessageEvent>::Notify(HUDInventoryChangeMessageEvent const &);
template BSTArrayIterator<BSTEventSink<HUDInventoryChangeMessageEvent> *> BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<HUDInventoryChangeMessageEvent> BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::begin();
template BSTArrayIterator<BSTEventSink<HUDInventoryChangeMessageEvent> *> BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<HUDInventoryChangeMessageEvent> BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::end();
