// The inline functions and templates of headers that the original's compiler wrote out for ParticlesOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSAVObjectEvent;
#endif

#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstscattertable.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template void BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSAVObjectEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSAVObjectEvent> *const &);
template unsigned int Find<BSTEventSink<BSAVObjectEvent> *, ArrayEqualFunctor<BSTEventSink<BSAVObjectEvent> *, BSTEventSink<BSAVObjectEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSAVObjectEvent> *>(BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSAVObjectEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSAVObjectEvent> *, BSTEventSink<BSAVObjectEvent> *> const &);
template unsigned int Find<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSAVObjectEvent> *>(BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSAVObjectEvent> *const &);
template bool IsInArray<BSTEventSink<BSAVObjectEvent> *, ArrayEqualFunctor<BSTEventSink<BSAVObjectEvent> *, BSTEventSink<BSAVObjectEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSAVObjectEvent> *>(BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSAVObjectEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSAVObjectEvent> *, BSTEventSink<BSAVObjectEvent> *> const &);
template bool IsInArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSAVObjectEvent> *>(BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSAVObjectEvent> *const &);
template BSTEventSink<BSAVObjectEvent>::~BSTEventSink();
template BSTEventSink<BSAVObjectEvent> *const & BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<BSAVObjectEvent> *, BSTEventSink<BSAVObjectEvent> *>::operator()(BSTEventSink<BSAVObjectEvent> *const &, BSTEventSink<BSAVObjectEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSAVObjectEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
#ifndef BETAVERSION
template struct Emit<const NiPointer<NiAVObject> & (BSAVObjectEvent::*)() const, &BSAVObjectEvent::QObject>;
#endif
template void BSTEventSource<BSAVObjectEvent>::RegisterSink(BSTEventSink<BSAVObjectEvent> *);
template void BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BSAVObjectEvent>::UnregisterSink(BSTEventSink<BSAVObjectEvent> *);
#endif
