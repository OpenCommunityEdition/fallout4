// The inline functions and templates of headers that the original's compiler wrote out for DeferredDeleterOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "game/misc/deferreddeleter.h"
#endif

#ifdef BETAVERSION
// template void BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::ConstructItems<IBSTextWidget *const &>(unsigned int, unsigned int, IBSTextWidget *const &);
#ifndef BETAVERSION
template BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::BSTArray();
#endif
#ifndef BETAVERSION
template BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::~BSTArray();
#endif
template BSTEventSink<DeferredDeleter::QueueStatusEvent>::~BSTEventSink();
template BSTPoint2<float, BSTPointDefaultOps<float>> & BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template float & BSTPoint2<float, BSTPointDefaultOps<float>>::operator[](unsigned int);
#ifndef BETAVERSION
template unsigned int BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::Add(IBSTextWidget *const &);
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::AddUninitialized();
#endif
#ifndef BETAVERSION
template void BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::Clear(bool);
#endif
template void BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
#ifndef BETAVERSION
template void BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
template bool BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif
