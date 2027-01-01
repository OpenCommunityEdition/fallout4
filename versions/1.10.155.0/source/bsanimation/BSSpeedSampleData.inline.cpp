// The inline functions and templates of headers that the original's compiler wrote out for BSSpeedSampleData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bsspeedsampledata.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"

template BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>();
template BSTArray<NiPoint2, BSTArrayHeapAllocator>::BSTArray<NiPoint2, BSTArrayHeapAllocator>();
template BSSpeedSampleStateData::DirectionSampleData & BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPoint2 & BSTArray<NiPoint2, BSTArrayHeapAllocator>::operator[](unsigned int);
template void BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPoint2, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template bool BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPoint2, BSTArrayHeapAllocator>::SetSize(unsigned int);

#ifdef BETAVERSION
template void BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::ConstructItems<BSSpeedSampleStateData::DirectionSampleData const &>(unsigned int, unsigned int, BSSpeedSampleStateData::DirectionSampleData const &);
template bool BSTArray<NiPoint2, BSTArrayHeapAllocator>::CopyTo<NiPoint2, BSTArrayHeapAllocator>(BSTArray<NiPoint2, BSTArrayHeapAllocator> &) const;
template BSTArray<NiPoint2, BSTArrayHeapAllocator>::BSTArray(BSTArray<NiPoint2, BSTArrayHeapAllocator> const &);
template BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData>::BSTArrayConstIterator(BSSpeedSampleStateData::DirectionSampleData const *);
template BSTArrayConstIterator<NiPoint2>::BSTArrayConstIterator(NiPoint2 const *);
template BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData>::~BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData>();
template BSTArrayConstIterator<NiPoint2>::~BSTArrayConstIterator<NiPoint2>();
template bool BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData>::operator!=(BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData> const &) const;
template bool BSTArrayConstIterator<NiPoint2>::operator!=(BSTArrayConstIterator<NiPoint2> const &) const;
template BSSpeedSampleStateData::DirectionSampleData const & BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPoint2 const & BSTArray<NiPoint2, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSSpeedSampleStateData::DirectionSampleData const & BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData>::operator*() const;
template NiPoint2 const & BSTArrayConstIterator<NiPoint2>::operator*() const;
template BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData> & BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData>::operator++();
template BSTArrayConstIterator<NiPoint2> & BSTArrayConstIterator<NiPoint2>::operator++();
template unsigned int BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::Add(BSSpeedSampleStateData::DirectionSampleData const &);
template unsigned int BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::AddUninitialized();
template bool BSTArray<NiPoint2, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template unsigned int BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData> BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<NiPoint2> BSTArray<NiPoint2, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData> BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<NiPoint2> BSTArray<NiPoint2, BSTArrayHeapAllocator>::end() const;
#endif
