// The inline functions and templates of headers that the original's compiler wrote out for TrespassPackage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Trespass { struct __declspec(dllexport) Event; }
class __declspec(dllexport) TrespassPackage;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/custompackages/trespasspackage.h"
#include "shared/misc/lipsynchanimdb.h"

template void BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<Trespass::Event> *const &>(unsigned int, unsigned int, BSTEventSink<Trespass::Event> *const &);
template unsigned int Find<BSTEventSink<Trespass::Event> *, ArrayEqualFunctor<BSTEventSink<Trespass::Event> *, BSTEventSink<Trespass::Event> *>, BSTArrayHeapAllocator, BSTEventSink<Trespass::Event> *>(BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<Trespass::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<Trespass::Event> *, BSTEventSink<Trespass::Event> *> const &);
template unsigned int Find<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator, BSTEventSink<Trespass::Event> *>(BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<Trespass::Event> *const &);
template bool IsInArray<BSTEventSink<Trespass::Event> *, ArrayEqualFunctor<BSTEventSink<Trespass::Event> *, BSTEventSink<Trespass::Event> *>, BSTArrayHeapAllocator, BSTEventSink<Trespass::Event> *>(BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<Trespass::Event> *const &, ArrayEqualFunctor<BSTEventSink<Trespass::Event> *, BSTEventSink<Trespass::Event> *> const &);
template bool IsInArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator, BSTEventSink<Trespass::Event> *>(BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<Trespass::Event> *const &);
template BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<Trespass::Event> *>::BSTArrayConstIterator(BSTEventSink<Trespass::Event> *const *);
template BSTArrayIterator<BSTEventSink<Trespass::Event> *>::BSTArrayIterator(BSTEventSink<Trespass::Event> **);
template BSTEventSource<Trespass::Event>::BSTEventSource();
template BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<Trespass::Event> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<Trespass::Event> *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<Trespass::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<Trespass::Event> *> const &) const;
template BSTEventSink<Trespass::Event> *const & BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<Trespass::Event> *& BSTArrayIterator<BSTEventSink<Trespass::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<Trespass::Event> *> & BSTArrayIterator<BSTEventSink<Trespass::Event> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<Trespass::Event> *, BSTEventSink<Trespass::Event> *>::operator()(BSTEventSink<Trespass::Event> *const &, BSTEventSink<Trespass::Event> *const &) const;
template unsigned int BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<Trespass::Event> *const &);
template unsigned int BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<Trespass::Event>::Notify(Trespass::Event const &);
template void BSTEventSource<Trespass::Event>::RegisterSink(BSTEventSink<Trespass::Event> *);
template void BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<Trespass::Event>::UnregisterSink(BSTEventSink<Trespass::Event> *);
template BSTArrayIterator<BSTEventSink<Trespass::Event> *> BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<Trespass::Event> *> BSTArray<BSTEventSink<Trespass::Event> *, BSTArrayHeapAllocator>::end();
