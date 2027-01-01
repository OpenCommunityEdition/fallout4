// The inline functions and templates of headers that the original's compiler wrote out for BSNavmeshGrid.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"

template void ArrayBuildHeap<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator> &, unsigned int, unsigned int, ArrayQuickSortFunctor<unsigned short> const &);
template void ArrayBuildHeap<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSTArrayHeapAllocator>(BSTArray<unsigned short, BSTArrayHeapAllocator> &, unsigned int, unsigned int, ArrayQuickSortFunctor<unsigned short> const &);
template void HeapSort<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator> &, ArrayQuickSortFunctor<unsigned short> const &);
template void HeapSort<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSTArrayHeapAllocator>(BSTArray<unsigned short, BSTArrayHeapAllocator> &, ArrayQuickSortFunctor<unsigned short> const &);
template void HeapSort<unsigned short, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator> &);
template void HeapSort<unsigned short, BSTArrayHeapAllocator>(BSTArray<unsigned short, BSTArrayHeapAllocator> &);
template bool IsInArray<unsigned short, ArrayEqualFunctor<unsigned short, unsigned short>, BSTArrayHeapAllocator, unsigned short>(BSTArray<unsigned short, BSTArrayHeapAllocator> const &, unsigned short const &, ArrayEqualFunctor<unsigned short, unsigned short> const &);
template bool IsInArray<unsigned short, BSTArrayHeapAllocator, unsigned short>(BSTArray<unsigned short, BSTArrayHeapAllocator> const &, unsigned short const &);
template bool BSPathingStreamWrite::Write<BSTArray<unsigned short, BSTArrayHeapAllocator>>(BSTArray<unsigned short, BSTArrayHeapAllocator> const &);
template BSTArray<unsigned short, BSTArrayHeapAllocator> const *&& std::move<BSTArray<unsigned short, BSTArrayHeapAllocator> const *&>(BSTArray<unsigned short, BSTArrayHeapAllocator> const *&);
template unsigned int BSTArray<BSTArray<unsigned short, BSTArrayHeapAllocator> const *, BSTArrayHeapAllocator>::Add(BSTArray<unsigned short, BSTArrayHeapAllocator> const *&&);
template unsigned int BSTArray<BSTArray<unsigned short, BSTArrayHeapAllocator> const *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned short const & BSTArray<unsigned short, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template void BSTArray<unsigned short, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<unsigned short, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<unsigned short, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template bool BSPathingStream::Trait<BSTArray<unsigned short, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<unsigned short, BSTArrayHeapAllocator> const &);
