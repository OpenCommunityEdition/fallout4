// The inline functions and templates of headers that the original's compiler wrote out for BSJobs.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bssystem/bsjobs.h"

template unsigned int BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::Add<int>(int);
template unsigned int BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::Add<unsigned int>(unsigned int);
template void BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::ConstructItems<BSJobs::JobList *const &>(unsigned int, unsigned int, BSJobs::JobList *const &);
template void BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::ConstructItems<BSTAtomicValue<__int64> const &>(unsigned int, unsigned int, BSTAtomicValue<__int64> const &);
template void BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::ConstructItems<int>(unsigned int, unsigned int, int);
template void BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::ConstructItems<unsigned int>(unsigned int, unsigned int, unsigned int);
