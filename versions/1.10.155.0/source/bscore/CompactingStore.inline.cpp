// The inline functions and templates of headers that the original's compiler wrote out for CompactingStore.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace CompactingStore { class __declspec(dllexport) HandleType; }
namespace CompactingStore { class __declspec(dllexport) Accessor; }

#include "bscore/bstobjectarena.h"
#include "bscore/compactingstore.h"
#include "bscore/compactingstorecommon.h"

template BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(CompactingStore::HandleType *, BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template bool BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template CompactingStore::HandleType & BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template unsigned int BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Add(CompactingStore::HandleType const &);
template BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::End() const;
template char const * BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Page const *);
template CompactingStore::HandleType const * BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<CompactingStore::HandleType, BSTObjectArenaScrapAlloc, 32>::Reserve();
