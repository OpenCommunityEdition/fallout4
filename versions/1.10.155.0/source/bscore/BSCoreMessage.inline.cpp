// The inline functions and templates of headers that the original's compiler wrote out for BSCoreMessage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace BSCoreMessage { struct __declspec(dllexport) Event; }
#endif

#include "bscore/bscoremessage.h"
#include "bscore/bscoremessage.local.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#ifdef BETAVERSION
#include "bscore/win32/bscoreutils_win32.inl"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSCoreMessage::Event> *const &>(unsigned int, unsigned int, BSTEventSink<BSCoreMessage::Event> *const &);
template unsigned int Find<BSTEventSink<BSCoreMessage::Event> *, ArrayEqualFunctor<BSTEventSink<BSCoreMessage::Event> *, BSTEventSink<BSCoreMessage::Event> *>, BSTArrayHeapAllocator, BSTEventSink<BSCoreMessage::Event> *>(BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSCoreMessage::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSCoreMessage::Event> *, BSTEventSink<BSCoreMessage::Event> *> const &);
template unsigned int Find<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator, BSTEventSink<BSCoreMessage::Event> *>(BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSCoreMessage::Event> *const &);
template bool IsInArray<BSTEventSink<BSCoreMessage::Event> *, ArrayEqualFunctor<BSTEventSink<BSCoreMessage::Event> *, BSTEventSink<BSCoreMessage::Event> *>, BSTArrayHeapAllocator, BSTEventSink<BSCoreMessage::Event> *>(BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSCoreMessage::Event> *const &, ArrayEqualFunctor<BSTEventSink<BSCoreMessage::Event> *, BSTEventSink<BSCoreMessage::Event> *> const &);
template bool IsInArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator, BSTEventSink<BSCoreMessage::Event> *>(BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSCoreMessage::Event> *const &);
template BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTEventSource<BSCoreMessage::Event>::BSTEventSource();
template BSTSingletonImplicit<BSCoreMessage::MessageSource>::BSTSingletonImplicit();
template BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTEventSource<BSCoreMessage::Event>::~BSTEventSource();
template BSTSingletonImplicit<BSCoreMessage::MessageSource>::~BSTSingletonImplicit();
template BSTEventSink<BSCoreMessage::Event> *const & BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<BSCoreMessage::Event> *, BSTEventSink<BSCoreMessage::Event> *>::operator()(BSTEventSink<BSCoreMessage::Event> *const &, BSTEventSink<BSCoreMessage::Event> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSCoreMessage::Event> *const &);
template unsigned int BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSCoreMessage::MessageSource & BSTSingletonImplicit<BSCoreMessage::MessageSource>::QInstance();
template void BSTEventSource<BSCoreMessage::Event>::RegisterSink(BSTEventSink<BSCoreMessage::Event> *);
template void BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BSCoreMessage::Event>::UnregisterSink(BSTEventSink<BSCoreMessage::Event> *);

#ifdef BETAVERSION
template int strcat_s<1300>(char (&)[1300], char const *);
template BSTArrayConstIterator<BSTEventSink<BSCoreMessage::Event> *>::BSTArrayConstIterator(BSTEventSink<BSCoreMessage::Event> *const *);
template BSTArrayIterator<BSTEventSink<BSCoreMessage::Event> *>::BSTArrayIterator(BSTEventSink<BSCoreMessage::Event> **);
template BSTArrayConstIterator<BSTEventSink<BSCoreMessage::Event> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSCoreMessage::Event> *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<BSCoreMessage::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSCoreMessage::Event> *> const &) const;
template BSTEventSink<BSCoreMessage::Event> *& BSTArrayIterator<BSTEventSink<BSCoreMessage::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSCoreMessage::Event> *> & BSTArrayIterator<BSTEventSink<BSCoreMessage::Event> *>::operator++();
template struct Emit<void (*)(), &BSDebugBreak>;
template void BSTEventSource<BSCoreMessage::Event>::Notify(BSCoreMessage::Event const &);
template BSTArrayIterator<BSTEventSink<BSCoreMessage::Event> *> BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSCoreMessage::Event> *> BSTArray<BSTEventSink<BSCoreMessage::Event> *, BSTArrayHeapAllocator>::end();
#endif
