// The inline functions and templates of headers that the original's compiler wrote out for bhkCharacterPointCollector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include <xmmintrin.h>
#include "bscore/bscoretypes.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkcharacterpointcollector.h"
#include "bshavok/bhkconvert.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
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
template bhkCharacterPointCollector::CollisionData const & BSTArrayConstIterator<bhkCharacterPointCollector::CollisionData>::operator*() const;
template bhkCharacterPointCollector::CollisionData & BSTArrayIterator<bhkCharacterPointCollector::CollisionData>::operator*() const;
template BSTArrayConstIterator<bhkCharacterPointCollector::CollisionData> & BSTArrayConstIterator<bhkCharacterPointCollector::CollisionData>::operator++();
template BSTArrayIterator<bhkCharacterPointCollector::CollisionData> & BSTArrayIterator<bhkCharacterPointCollector::CollisionData>::operator++();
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
template hknpCollisionResult & hkArrayBase<hknpCollisionResult>::_expandOne(hkMemoryAllocator &);
template BSTArrayIterator<bhkCharacterPointCollector::CollisionData> BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayConstIterator<bhkCharacterPointCollector::CollisionData> BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin() const;
template BSTArrayIterator<bhkCharacterPointCollector::CollisionData> BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::end();
template BSTArrayConstIterator<bhkCharacterPointCollector::CollisionData> BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::end() const;
template hknpCollisionResult & hkArray<hknpCollisionResult, hkContainerHeapAllocator>::expandOne();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) bhkCharacterPointCollector::CollisionData(); }
#pragma inline_depth()
