// The inline functions and templates of headers that the original's compiler wrote out for bhkCharacterPointCollector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkcharacterpointcollector.h"
#include "bshavok/bhknpcollisionobject.h"

template void BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<bhkCharacterPointCollector::CollisionData const &>(unsigned int, unsigned int, bhkCharacterPointCollector::CollisionData const &);
template BSContainer::ForEachResult BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ForEach<bhkCharacterPointCollector::CollisionHandlerFunc>(bhkCharacterPointCollector::CollisionHandlerFunc &);
template BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray();
template BSTArrayConstIterator<bhkCharacterPointCollector::CollisionData>::BSTArrayConstIterator(bhkCharacterPointCollector::CollisionData const *);
template BSTArrayConstIterator<bhkCharacterPointCollector::CollisionData>::BSTArrayConstIterator(BSTArrayConstIterator<bhkCharacterPointCollector::CollisionData> const &);
template BSTArrayIterator<bhkCharacterPointCollector::CollisionData>::BSTArrayIterator(bhkCharacterPointCollector::CollisionData *);
template BSTArrayIterator<bhkCharacterPointCollector::CollisionData>::BSTArrayIterator(BSTArrayIterator<bhkCharacterPointCollector::CollisionData> const &);
template BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArrayConstIterator<bhkCharacterPointCollector::CollisionData>::~BSTArrayConstIterator();
template BSTArrayIterator<bhkCharacterPointCollector::CollisionData>::~BSTArrayIterator();
template BSTArrayIterator<bhkCharacterPointCollector::CollisionData> const & BSTArrayIterator<bhkCharacterPointCollector::CollisionData>::operator=(BSTArrayIterator<bhkCharacterPointCollector::CollisionData> const &);
template bool BSTArrayConstIterator<bhkCharacterPointCollector::CollisionData>::operator!=(BSTArrayConstIterator<bhkCharacterPointCollector::CollisionData> const &) const;
template bhkCharacterPointCollector::CollisionData & BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[](unsigned int);
template bhkCharacterPointCollector::CollisionData const & BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[](unsigned int) const;
template unsigned int BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(bhkCharacterPointCollector::CollisionData const &);
template unsigned int BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template void BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::GetIndex(BSTArrayIterator<bhkCharacterPointCollector::CollisionData>);
template void BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<bhkCharacterPointCollector::CollisionData> BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::RemoveAt(BSTArrayIterator<bhkCharacterPointCollector::CollisionData>);
template BSTArrayIterator<bhkCharacterPointCollector::CollisionData> BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::RemoveFast(BSTArrayIterator<bhkCharacterPointCollector::CollisionData>);
template void BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<bhkCharacterPointCollector::CollisionData> BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayConstIterator<bhkCharacterPointCollector::CollisionData> BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin() const;
template BSTArrayIterator<bhkCharacterPointCollector::CollisionData> BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::end();
template BSTArrayConstIterator<bhkCharacterPointCollector::CollisionData> BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::end() const;
