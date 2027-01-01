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
