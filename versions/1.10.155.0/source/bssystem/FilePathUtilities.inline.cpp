// The inline functions and templates of headers that the original's compiler wrote out for FilePathUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsstring.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bsttuple.h"

template unsigned int BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Add<char const *, __int64>(char const *, __int64);
template unsigned int BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Add<char const *, unsigned __int64>(char const *, unsigned __int64);
template unsigned __int64 BSStrrchr<char, 260, ::FixedLengthMemoryManagementPol>(BSStringT<char, 260, ::FixedLengthMemoryManagementPol> const &, char);
template BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTTuple<char const *, unsigned __int64>::BSTTuple(char const *const &, unsigned __int64 const &);
template BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<char const *, unsigned __int64> *, BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template bool BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTTuple<char const *, unsigned __int64> * BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator->();
template BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::End() const;
template char const * BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<char const *, unsigned __int64> const * BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Reserve();

#ifdef BETAVERSION
template void BSTObjectArena<BSTTuple<char const *, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
