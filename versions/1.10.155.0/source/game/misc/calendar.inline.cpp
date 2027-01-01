// The inline functions and templates of headers that the original's compiler wrote out for calendar.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace DaysPassed { struct __declspec(dllexport) Event; }
namespace HourPassed { struct __declspec(dllexport) Event; }

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "game/misc/calendar.h"

template void BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<DaysPassed::Event> *const &>(unsigned int, unsigned int, BSTEventSink<DaysPassed::Event> *const &);
template void BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HourPassed::Event> *const &>(unsigned int, unsigned int, BSTEventSink<HourPassed::Event> *const &);
template unsigned int Find<BSTEventSink<DaysPassed::Event> *, ArrayEqualFunctor<BSTEventSink<DaysPassed::Event> *, BSTEventSink<DaysPassed::Event> *>, BSTArrayHeapAllocator, BSTEventSink<DaysPassed::Event> *>(BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DaysPassed::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<DaysPassed::Event> *, BSTEventSink<DaysPassed::Event> *> const &);
template unsigned int Find<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator, BSTEventSink<DaysPassed::Event> *>(BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DaysPassed::Event> *const &);
template unsigned int Find<BSTEventSink<HourPassed::Event> *, ArrayEqualFunctor<BSTEventSink<HourPassed::Event> *, BSTEventSink<HourPassed::Event> *>, BSTArrayHeapAllocator, BSTEventSink<HourPassed::Event> *>(BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<HourPassed::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<HourPassed::Event> *, BSTEventSink<HourPassed::Event> *> const &);
template unsigned int Find<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator, BSTEventSink<HourPassed::Event> *>(BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<HourPassed::Event> *const &);
template bool IsInArray<BSTEventSink<DaysPassed::Event> *, ArrayEqualFunctor<BSTEventSink<DaysPassed::Event> *, BSTEventSink<DaysPassed::Event> *>, BSTArrayHeapAllocator, BSTEventSink<DaysPassed::Event> *>(BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DaysPassed::Event> *const &, ArrayEqualFunctor<BSTEventSink<DaysPassed::Event> *, BSTEventSink<DaysPassed::Event> *> const &);
template bool IsInArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator, BSTEventSink<DaysPassed::Event> *>(BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DaysPassed::Event> *const &);
template bool IsInArray<BSTEventSink<HourPassed::Event> *, ArrayEqualFunctor<BSTEventSink<HourPassed::Event> *, BSTEventSink<HourPassed::Event> *>, BSTArrayHeapAllocator, BSTEventSink<HourPassed::Event> *>(BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<HourPassed::Event> *const &, ArrayEqualFunctor<BSTEventSink<HourPassed::Event> *, BSTEventSink<HourPassed::Event> *> const &);
template bool IsInArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator, BSTEventSink<HourPassed::Event> *>(BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<HourPassed::Event> *const &);
template BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<DaysPassed::Event> *>::BSTArrayConstIterator(BSTEventSink<DaysPassed::Event> *const *);
template BSTArrayConstIterator<BSTEventSink<HourPassed::Event> *>::BSTArrayConstIterator(BSTEventSink<HourPassed::Event> *const *);
template BSTArrayIterator<BSTEventSink<DaysPassed::Event> *>::BSTArrayIterator(BSTEventSink<DaysPassed::Event> **);
template BSTArrayIterator<BSTEventSink<HourPassed::Event> *>::BSTArrayIterator(BSTEventSink<HourPassed::Event> **);
template BSTEventSource<DaysPassed::Event>::BSTEventSource<DaysPassed::Event>();
template BSTEventSource<HourPassed::Event>::BSTEventSource<HourPassed::Event>();
template BSTSingletonSDM<Calendar, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<Calendar, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<Calendar, BSTSingletonSDMOpStaticBuffer<Calendar>>>::BSTSingletonSDMBase<BSTSDMTraits<Calendar, BSTSingletonSDMOpStaticBuffer<Calendar>>>();
template BSTSingletonSDMOpStaticBuffer<Calendar>::BSTSingletonSDMOpStaticBuffer<Calendar>();
template BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<DaysPassed::Event> *>::~BSTArrayConstIterator<BSTEventSink<DaysPassed::Event> *>();
template BSTArrayConstIterator<BSTEventSink<HourPassed::Event> *>::~BSTArrayConstIterator<BSTEventSink<HourPassed::Event> *>();
template BSTArrayIterator<BSTEventSink<DaysPassed::Event> *>::~BSTArrayIterator<BSTEventSink<DaysPassed::Event> *>();
template BSTArrayIterator<BSTEventSink<HourPassed::Event> *>::~BSTArrayIterator<BSTEventSink<HourPassed::Event> *>();
template BSTSingletonSDM<Calendar, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<Calendar, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<Calendar, BSTSingletonSDMOpStaticBuffer<Calendar>>>::~BSTSingletonSDMBase<BSTSDMTraits<Calendar, BSTSingletonSDMOpStaticBuffer<Calendar>>>();
template BSTSingletonSDMOpStaticBuffer<Calendar>::~BSTSingletonSDMOpStaticBuffer<Calendar>();
template bool BSTArrayConstIterator<BSTEventSink<DaysPassed::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<DaysPassed::Event> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<HourPassed::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HourPassed::Event> *> const &) const;
template BSTEventSink<DaysPassed::Event> *const & BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<HourPassed::Event> *const & BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<DaysPassed::Event> *& BSTArrayIterator<BSTEventSink<DaysPassed::Event> *>::operator*() const;
template BSTEventSink<HourPassed::Event> *& BSTArrayIterator<BSTEventSink<HourPassed::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<DaysPassed::Event> *> & BSTArrayIterator<BSTEventSink<DaysPassed::Event> *>::operator++();
template BSTArrayIterator<BSTEventSink<HourPassed::Event> *> & BSTArrayIterator<BSTEventSink<HourPassed::Event> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<DaysPassed::Event> *, BSTEventSink<DaysPassed::Event> *>::operator()(BSTEventSink<DaysPassed::Event> *const &, BSTEventSink<DaysPassed::Event> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<HourPassed::Event> *, BSTEventSink<HourPassed::Event> *>::operator()(BSTEventSink<HourPassed::Event> *const &, BSTEventSink<HourPassed::Event> *const &) const;
template unsigned int BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<DaysPassed::Event> *const &);
template unsigned int BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<HourPassed::Event> *const &);
template unsigned int BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<DaysPassed::Event>::Notify(DaysPassed::Event const &);
template void BSTEventSource<HourPassed::Event>::Notify(HourPassed::Event const &);
template void BSTEventSource<DaysPassed::Event>::RegisterSink(BSTEventSink<DaysPassed::Event> *);
template void BSTEventSource<HourPassed::Event>::RegisterSink(BSTEventSink<HourPassed::Event> *);
template void BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<DaysPassed::Event>::UnregisterSink(BSTEventSink<DaysPassed::Event> *);
template void BSTEventSource<HourPassed::Event>::UnregisterSink(BSTEventSink<HourPassed::Event> *);
template BSTArrayIterator<BSTEventSink<DaysPassed::Event> *> BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<HourPassed::Event> *> BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<DaysPassed::Event> *> BSTArray<BSTEventSink<DaysPassed::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<HourPassed::Event> *> BSTArray<BSTEventSink<HourPassed::Event> *, BSTArrayHeapAllocator>::end();
