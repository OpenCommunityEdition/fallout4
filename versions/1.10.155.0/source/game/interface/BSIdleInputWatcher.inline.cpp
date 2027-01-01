// The inline functions and templates of headers that the original's compiler wrote out for BSIdleInputWatcher.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) IdleInputEvent;
class __declspec(dllexport) BSIdleInputWatcher;
class __declspec(dllexport) InputEvent;
class __declspec(dllexport) Movie;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "bsmovie/movieplayer.h"
#include "game/interface/bsidleinputwatcher.h"

template void BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<IdleInputEvent> *const &>(unsigned int, unsigned int, BSTEventSink<IdleInputEvent> *const &);
template unsigned int Find<BSTEventSink<IdleInputEvent> *, ArrayEqualFunctor<BSTEventSink<IdleInputEvent> *, BSTEventSink<IdleInputEvent> *>, BSTArrayHeapAllocator, BSTEventSink<IdleInputEvent> *>(BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<IdleInputEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<IdleInputEvent> *, BSTEventSink<IdleInputEvent> *> const &);
template unsigned int Find<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator, BSTEventSink<IdleInputEvent> *>(BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<IdleInputEvent> *const &);
template bool IsInArray<BSTEventSink<IdleInputEvent> *, ArrayEqualFunctor<BSTEventSink<IdleInputEvent> *, BSTEventSink<IdleInputEvent> *>, BSTArrayHeapAllocator, BSTEventSink<IdleInputEvent> *>(BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<IdleInputEvent> *const &, ArrayEqualFunctor<BSTEventSink<IdleInputEvent> *, BSTEventSink<IdleInputEvent> *> const &);
template bool IsInArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator, BSTEventSink<IdleInputEvent> *>(BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<IdleInputEvent> *const &);
template BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<IdleInputEvent> *>::BSTArrayConstIterator(BSTEventSink<IdleInputEvent> *const *);
template BSTArrayIterator<BSTEventSink<IdleInputEvent> *>::BSTArrayIterator(BSTEventSink<IdleInputEvent> **);
template BSTEventSource<IdleInputEvent>::BSTEventSource<IdleInputEvent>();
template BSTSingletonSDM<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>>>::BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>>>();
template BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>::BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>();
template BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<IdleInputEvent> *>::~BSTArrayConstIterator<BSTEventSink<IdleInputEvent> *>();
template BSTArrayIterator<BSTEventSink<IdleInputEvent> *>::~BSTArrayIterator<BSTEventSink<IdleInputEvent> *>();
template BSTEventSource<IdleInputEvent>::~BSTEventSource<IdleInputEvent>();
template BSTSingletonSDM<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher, BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>>>();
template BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>::~BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher>();
template bool BSTArrayConstIterator<BSTEventSink<IdleInputEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<IdleInputEvent> *> const &) const;
template BSTEventSink<IdleInputEvent> *const & BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<IdleInputEvent> *& BSTArrayIterator<BSTEventSink<IdleInputEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<IdleInputEvent> *> & BSTArrayIterator<BSTEventSink<IdleInputEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<IdleInputEvent> *, BSTEventSink<IdleInputEvent> *>::operator()(BSTEventSink<IdleInputEvent> *const &, BSTEventSink<IdleInputEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<IdleInputEvent> *const &);
template unsigned int BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<IdleInputEvent>::Notify(IdleInputEvent const &);
template void BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTEventSink<IdleInputEvent> *> BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<IdleInputEvent> *> BSTArray<BSTEventSink<IdleInputEvent> *, BSTArrayHeapAllocator>::end();
