// The inline functions and templates of headers that the original's compiler wrote out for DebugTextCaching.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bsresource/bsresourcecachedrive.h"
#include "game/debug/debugtextpages/debugtextcaching.local.h"
#endif

#ifdef BETAVERSION
template void BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSResource::CacheEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSResource::CacheEvent> *const &);
template unsigned int Find<BSTEventSink<BSResource::CacheEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent> *, BSTEventSink<BSResource::CacheEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::CacheEvent> *>(BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::CacheEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent> *, BSTEventSink<BSResource::CacheEvent> *> const &);
template unsigned int Find<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::CacheEvent> *>(BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::CacheEvent> *const &);
template bool IsInArray<BSTEventSink<BSResource::CacheEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent> *, BSTEventSink<BSResource::CacheEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::CacheEvent> *>(BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::CacheEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent> *, BSTEventSink<BSResource::CacheEvent> *> const &);
template bool IsInArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::CacheEvent> *>(BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::CacheEvent> *const &);
template BSTArray<CachedFileData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CachedFileData, BSTArrayHeapAllocator>::~BSTArray();
template BSTEventSink<BSResource::CacheEvent>::~BSTEventSink();
template BSTEventSink<BSResource::CacheEvent> *const & BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CachedFileData & BSTArray<CachedFileData, BSTArrayHeapAllocator>::operator[](unsigned int);
template bool ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent> *, BSTEventSink<BSResource::CacheEvent> *>::operator()(BSTEventSink<BSResource::CacheEvent> *const &, BSTEventSink<BSResource::CacheEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSResource::CacheEvent> *const &);
template unsigned int BSTArray<CachedFileData, BSTArrayHeapAllocator>::Add(CachedFileData &&);
template unsigned int BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CachedFileData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<CachedFileData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CachedFileData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSResource::CacheEvent>::RegisterSink(BSTEventSink<BSResource::CacheEvent> *);
template void BSTArray<BSTEventSink<BSResource::CacheEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BSResource::CacheEvent>::UnregisterSink(BSTEventSink<BSResource::CacheEvent> *);
#endif
