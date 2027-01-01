// The inline functions and templates of headers that the original's compiler wrote out for BSJobs.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bssystem/bsjobs.h"
#include "bssystem/bsjobs.local.h"

template unsigned int BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::Add<int>(int);
template void BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::ConstructItems<BSJobs::JobList *const &>(unsigned int, unsigned int, BSJobs::JobList *const &);
template void BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::ConstructItems<int>(unsigned int, unsigned int, int);
template BSJobs::JobThread::SubmitRingBuffer::Desc && std::move<BSJobs::JobThread::SubmitRingBuffer::Desc &>(BSJobs::JobThread::SubmitRingBuffer::Desc &);
template BSTAtomicValue<int> && std::move<BSTAtomicValue<int> &>(BSTAtomicValue<int> &);
template BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
