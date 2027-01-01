// The inline functions and templates of headers that the original's compiler wrote out for BSJobs.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bssystem/bsjobs.h"
#include "bssystem/bsjobs.local.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::Add<int>(int);
template unsigned int BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::Add<unsigned int>(unsigned int);
template void BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::ConstructItems<BSJobs::JobList *const &>(unsigned int, unsigned int, BSJobs::JobList *const &);
template void BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::ConstructItems<BSTAtomicValue<__int64> const &>(unsigned int, unsigned int, BSTAtomicValue<__int64> const &);
template void BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::ConstructItems<int>(unsigned int, unsigned int, int);
template void BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::ConstructItems<unsigned int>(unsigned int, unsigned int, unsigned int);
template BSJobs::JobThread::SubmitRingBuffer::Desc && std::move<BSJobs::JobThread::SubmitRingBuffer::Desc &>(BSJobs::JobThread::SubmitRingBuffer::Desc &);
template BSTAtomicValue<int> && std::move<BSTAtomicValue<int> &>(BSTAtomicValue<int> &);
template BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSJobs::JobList *>::BSTArrayConstIterator(BSJobs::JobList *const *);
template BSTArrayConstIterator<BSJobs::JobList *>::BSTArrayConstIterator(BSTArrayConstIterator<BSJobs::JobList *> const &);
template BSTArrayConstIterator<BSTAtomicValue<unsigned int>>::BSTArrayConstIterator(BSTAtomicValue<unsigned int> const *);
template BSTArrayConstIterator<BSTAtomicValue<__int64>>::BSTArrayConstIterator(BSTAtomicValue<__int64> const *);
template BSTArrayIterator<BSJobs::JobList *>::BSTArrayIterator(BSJobs::JobList **);
template BSTArrayIterator<BSJobs::JobList *>::BSTArrayIterator(BSTArrayIterator<BSJobs::JobList *> const &);
template BSTArrayIterator<BSTAtomicValue<unsigned int>>::BSTArrayIterator(BSTAtomicValue<unsigned int> *);
template BSTArrayIterator<BSTAtomicValue<__int64>>::BSTArrayIterator(BSTAtomicValue<__int64> *);
template BSTAtomicValue<unsigned __int64 volatile>::BSTAtomicValue(unsigned __int64);
template BSTAtomicValue<int>::BSTAtomicValue(int);
template BSTAtomicValue<__int64>::BSTAtomicValue(__int64);
template BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSJobs::JobList *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTAtomicValue<unsigned int>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTAtomicValue<__int64>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSJobs::JobList *>::~BSTArrayIterator();
template BSTArrayIterator<BSTAtomicValue<unsigned int>>::~BSTArrayIterator();
template BSTArrayIterator<BSTAtomicValue<__int64>>::~BSTArrayIterator();
template BSTArrayIterator<BSJobs::JobList *> const & BSTArrayIterator<BSJobs::JobList *>::operator=(BSTArrayIterator<BSJobs::JobList *> const &);
template BSTAtomicValue<__int64> & BSTAtomicValue<__int64>::operator=(__int64);
template bool BSTArrayConstIterator<BSJobs::JobList *>::operator!=(BSTArrayConstIterator<BSJobs::JobList *> const &) const;
template bool BSTArrayConstIterator<BSTAtomicValue<unsigned int>>::operator!=(BSTArrayConstIterator<BSTAtomicValue<unsigned int>> const &) const;
template bool BSTArrayConstIterator<BSTAtomicValue<__int64>>::operator!=(BSTArrayConstIterator<BSTAtomicValue<__int64>> const &) const;
template BSJobs::JobListLocal::JobInstance & BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTAtomicValue<unsigned int> & BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTAtomicValue<unsigned int> const & BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTAtomicValue<__int64> & BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTAtomicValue<__int64> * BSTArrayIterator<BSTAtomicValue<__int64>>::operator->() const;
template BSTAtomicValue<__int64> const & BSTArrayConstIterator<BSTAtomicValue<__int64>>::operator*() const;
template BSJobs::JobList *& BSTArrayIterator<BSJobs::JobList *>::operator*() const;
template BSTAtomicValue<unsigned int> & BSTArrayIterator<BSTAtomicValue<unsigned int>>::operator*() const;
template BSTArrayConstIterator<BSTAtomicValue<__int64>> & BSTArrayConstIterator<BSTAtomicValue<__int64>>::operator++();
template BSTArrayIterator<BSJobs::JobList *> & BSTArrayIterator<BSJobs::JobList *>::operator++();
template BSTArrayIterator<BSTAtomicValue<unsigned int>> & BSTArrayIterator<BSTAtomicValue<unsigned int>>::operator++();
template __int64 BSTAtomicValue<__int64>::operator++();
template int BSTAtomicValue<int>::operator--();
template __int64 BSTAtomicValue<__int64>::operator--();
template __int64 BSTAtomicValue<__int64>::operator+=(__int64);
template unsigned int BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::Add(BSJobs::JobList *const &);
template unsigned int BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::Add(BSTAtomicValue<__int64> const &);
template __int64 BSTAtomicValue<__int64>::Add(__int64);
template unsigned int BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<__int64 (*)(__int64 *, __int64), &BSAtomicAdd>;
template struct Emit<__int64 (*)(__int64 *, __int64, __int64), &BSAtomicCompareExchange>;
template struct Emit<__int64 (*)(__int64 &), &BSAtomicDecrement>;
template struct Emit<__int64 (*)(__int64 &), &BSAtomicIncrement>;
template struct Emit<void (*)(), &BSYield>;
template unsigned __int64 volatile BSTAtomicValue<unsigned __int64 volatile>::CAS(unsigned __int64, unsigned __int64);
template __int64 BSTAtomicValue<__int64>::CAS(__int64, __int64);
template void BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template int BSTAtomicValue<int>::Decrement();
template __int64 BSTAtomicValue<__int64>::Decrement();
template void BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned __int64 volatile BSTAtomicValue<unsigned __int64 volatile>::Get() const;
template int BSTAtomicValue<int>::Get() const;
template __int64 BSTAtomicValue<__int64>::Get() const;
template unsigned int BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSJobs::JobList *>);
template __int64 BSTAtomicValue<__int64>::Increment();
template bool BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::QAllocSize() const;
template BSTArrayIterator<BSTAtomicValue<__int64>> BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::RBegin();
template void BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSJobs::JobList *> BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSJobs::JobList *>);
template BSTArrayIterator<BSJobs::JobList *> BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSJobs::JobList *>);
template void BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<BSJobs::JobList *> BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTAtomicValue<unsigned int>> BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTAtomicValue<__int64>> BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSJobs::JobList *> BSTArray<BSJobs::JobList *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTAtomicValue<unsigned int>> BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTAtomicValue<__int64>> BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template unsigned int BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>::QAllocSize() const;
#endif
