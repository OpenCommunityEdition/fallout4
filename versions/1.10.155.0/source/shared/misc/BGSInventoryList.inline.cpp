// The inline functions and templates of headers that the original's compiler wrote out for BGSInventoryList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSLoadFormData;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"

template unsigned int BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::Add<unsigned int, unsigned int>(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::ConstructItems<unsigned int, unsigned int>(unsigned int, unsigned int, unsigned int, unsigned int);
template BSTTuple<unsigned int, unsigned int>::BSTTuple(unsigned int const &, unsigned int const &);
template unsigned int BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
