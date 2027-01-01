// The inline functions and templates of headers that the original's compiler wrote out for ControlsOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#endif

#ifdef BETAVERSION
template unsigned int BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::Add<float, float>(float, float);
template void BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::ConstructItems<float, float>(unsigned int, unsigned int, float, float);
template BSScrapArray<BSTPoint2<float, BSTPointDefaultOps<float>>>::BSScrapArray<BSTPoint2<float, BSTPointDefaultOps<float>>>();
template BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>();
template BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>::BSTArrayConstIterator(BSTPoint2<float, BSTPointDefaultOps<float>> const *);
template BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> const &);
template BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>::BSTArrayIterator(BSTPoint2<float, BSTPointDefaultOps<float>> *);
template BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>::BSTArrayIterator(BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> const &);
template BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::~BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>::~BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>();
template BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>::~BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>();
template BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> const & BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>::operator=(BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> const &);
template bool BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>::operator!=(BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> const &) const;
template BSTPoint2<float, BSTPointDefaultOps<float>> & BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTPoint2<float, BSTPointDefaultOps<float>> & BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>::operator*() const;
template BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> & BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>::operator++();
template unsigned int BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>);
template BSTPoint2<float, BSTPointDefaultOps<float>> & BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::GetLast();
template bool BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::QAllocSize() const;
template void BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>);
template BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>>);
template void BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::end();
#endif
