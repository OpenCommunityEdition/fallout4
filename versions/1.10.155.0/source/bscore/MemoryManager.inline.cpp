// The inline functions and templates of headers that the original's compiler wrote out for MemoryManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace MemoryManagement { struct __declspec(dllexport) PMPEvent; }
class __declspec(dllexport) IMemoryStore;
namespace CompactingStore { class __declspec(dllexport) Store; }
class __declspec(dllexport) MemoryManager;
#ifdef BETAVERSION
class __declspec(dllexport) NullMemoryTracker;
#endif

#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/compactingstore.h"
#include "bscore/imemorystore.h"
#include "bscore/memorymanager.h"
#include "bscore/memorymanager.local.h"
#include "bscore/newoverloads.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template MemoryManager::ThreadScrapHeap * BSAtomicCompareExchange<MemoryManager::ThreadScrapHeap *>(MemoryManager::ThreadScrapHeap *volatile *, MemoryManager::ThreadScrapHeap *, MemoryManager::ThreadScrapHeap *);
template MemoryManager::ThreadScrapHeap * BSAtomicCompareExchange<MemoryManager::ThreadScrapHeap *>(MemoryManager::ThreadScrapHeap *volatile *, MemoryManager::ThreadScrapHeap *, MemoryManager::ThreadScrapHeap *, BSIntToType<8>);
template void BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<MemoryManagement::PMPEvent> *const &>(unsigned int, unsigned int, BSTEventSink<MemoryManagement::PMPEvent> *const &);
template unsigned int Find<BSTEventSink<MemoryManagement::PMPEvent> *, ArrayEqualFunctor<BSTEventSink<MemoryManagement::PMPEvent> *, BSTEventSink<MemoryManagement::PMPEvent> *>, BSTArrayHeapAllocator, BSTEventSink<MemoryManagement::PMPEvent> *>(BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MemoryManagement::PMPEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<MemoryManagement::PMPEvent> *, BSTEventSink<MemoryManagement::PMPEvent> *> const &);
template unsigned int Find<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator, BSTEventSink<MemoryManagement::PMPEvent> *>(BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MemoryManagement::PMPEvent> *const &);
template bool IsInArray<BSTEventSink<MemoryManagement::PMPEvent> *, ArrayEqualFunctor<BSTEventSink<MemoryManagement::PMPEvent> *, BSTEventSink<MemoryManagement::PMPEvent> *>, BSTArrayHeapAllocator, BSTEventSink<MemoryManagement::PMPEvent> *>(BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MemoryManagement::PMPEvent> *const &, ArrayEqualFunctor<BSTEventSink<MemoryManagement::PMPEvent> *, BSTEventSink<MemoryManagement::PMPEvent> *> const &);
template bool IsInArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator, BSTEventSink<MemoryManagement::PMPEvent> *>(BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MemoryManagement::PMPEvent> *const &);
template BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<MemoryManagement::PMPEvent> *>::BSTArrayConstIterator(BSTEventSink<MemoryManagement::PMPEvent> *const *);
template BSTArrayIterator<BSTEventSink<MemoryManagement::PMPEvent> *>::BSTArrayIterator(BSTEventSink<MemoryManagement::PMPEvent> **);
template BSTEventSource<MemoryManagement::PMPEvent>::BSTEventSource();
template BSTSingletonImplicit<MemoryManagement::PMPEventSource>::BSTSingletonImplicit();
template BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<MemoryManagement::PMPEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<MemoryManagement::PMPEvent> *>::~BSTArrayIterator();
template BSTSingletonImplicit<MemoryManagement::PMPEventSource>::~BSTSingletonImplicit();
template bool BSTArrayConstIterator<BSTEventSink<MemoryManagement::PMPEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<MemoryManagement::PMPEvent> *> const &) const;
template BSTEventSink<MemoryManagement::PMPEvent> *const & BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<MemoryManagement::PMPEvent> *& BSTArrayIterator<BSTEventSink<MemoryManagement::PMPEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<MemoryManagement::PMPEvent> *> & BSTArrayIterator<BSTEventSink<MemoryManagement::PMPEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<MemoryManagement::PMPEvent> *, BSTEventSink<MemoryManagement::PMPEvent> *>::operator()(BSTEventSink<MemoryManagement::PMPEvent> *const &, BSTEventSink<MemoryManagement::PMPEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<MemoryManagement::PMPEvent> *const &);
template unsigned int BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<MemoryManagement::PMPEvent>::Notify(MemoryManagement::PMPEvent const &);
template struct Emit<void (*)(void *), &OriginalAlignedFree>;
template struct Emit<void * (*)(unsigned __int64, unsigned __int64), &OriginalAlignedMalloc>;
template struct Emit<void (*)(void *), &OriginalFree>;
template struct Emit<void * (*)(unsigned __int64), &OriginalMalloc>;
template struct Emit<unsigned __int64 (*)(const void *), &Originalmsize>;
template void BSTEventSource<MemoryManagement::PMPEvent>::RegisterSink(BSTEventSink<MemoryManagement::PMPEvent> *);
template void BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<MemoryManagement::PMPEvent>::UnregisterSink(BSTEventSink<MemoryManagement::PMPEvent> *);
template BSTArrayIterator<BSTEventSink<MemoryManagement::PMPEvent> *> BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<MemoryManagement::PMPEvent> *> BSTArray<BSTEventSink<MemoryManagement::PMPEvent> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template MemoryManagement::TrackExternalStoreEntry * BSAtomicCompareExchange<MemoryManagement::TrackExternalStoreEntry *>(MemoryManagement::TrackExternalStoreEntry *volatile *, MemoryManagement::TrackExternalStoreEntry *, MemoryManagement::TrackExternalStoreEntry *);
template MemoryManagement::TrackExternalStoreEntry * BSAtomicCompareExchange<MemoryManagement::TrackExternalStoreEntry *>(MemoryManagement::TrackExternalStoreEntry *volatile *, MemoryManagement::TrackExternalStoreEntry *, MemoryManagement::TrackExternalStoreEntry *, BSIntToType<8>);
template BSTSingletonExplicit<NullMemoryTracker>::BSTSingletonExplicit();
template BSTSingletonExplicit<NullMemoryTracker>::~BSTSingletonExplicit();
template bool BSTSingletonExplicit<NullMemoryTracker>::QInitialized();
template NullMemoryTracker & BSTSingletonExplicit<NullMemoryTracker>::QInstance();
template NullMemoryTracker *& BSTSingletonExplicit<NullMemoryTracker>::QinstancePtr();
#endif
