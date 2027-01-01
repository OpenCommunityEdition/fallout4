// The inline functions and templates of headers that the original's compiler wrote out for BSSubBehaviorGraphSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"

template unsigned int BSTArray<BSFixedString, BSTArrayHeapAllocator>::Add<BSFixedString const &>(BSFixedString const &);
template unsigned int BSCRC32::CRC<SubgraphHandle>(SubgraphHandle const &, unsigned int);
template unsigned int BSCRC32::CRC<SubgraphHandle>(SubgraphHandle const &, unsigned int, BSIntToType<8>);
template void BSTArray<unsigned char, BSTArrayHeapAllocator>::ConstructItems<unsigned char const &>(unsigned int, unsigned int, unsigned char const &);
template BSTArray<unsigned char, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTScatterTableDefaultHashPolicy<SubgraphHandle>::BSTScatterTableDefaultHashPolicy<SubgraphHandle>();
template BSTScatterTableDefaultHashPolicy<SubgraphHandle>::~BSTScatterTableDefaultHashPolicy<SubgraphHandle>();
template unsigned int BSTArray<unsigned char, BSTArrayHeapAllocator>::Add(unsigned char const &);
template unsigned int BSTArray<unsigned char, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned char & BSTArray<unsigned char, BSTArrayHeapAllocator>::GetLast();
template unsigned int BSTScatterTableDefaultHashPolicy<SubgraphHandle>::Hash(SubgraphHandle const &) const;
template bool BSTArray<unsigned char, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<unsigned char, BSTArrayHeapAllocator>::RemoveLast();
