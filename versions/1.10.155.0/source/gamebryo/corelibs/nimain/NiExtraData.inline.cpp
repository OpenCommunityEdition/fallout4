// The inline functions and templates of headers that the original's compiler wrote out for NiExtraData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template void BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<NiExtraData> const &>(unsigned int, unsigned int, NiPointer<NiExtraData> const &);
template BSTArrayConstIterator<NiPointer<NiExtraData>>::BSTArrayConstIterator(NiPointer<NiExtraData> const *);
template BSTArrayIterator<NiPointer<NiExtraData>>::BSTArrayIterator(NiPointer<NiExtraData> *);
template NiPointer<NiExtraData>::NiPointer(NiPointer<NiExtraData> const &);
template BSTArrayConstIterator<NiPointer<NiExtraData>>::~BSTArrayConstIterator<NiPointer<NiExtraData>>();
template BSTArrayIterator<NiPointer<NiExtraData>>::~BSTArrayIterator<NiPointer<NiExtraData>>();
template bool BSTArrayConstIterator<NiPointer<NiExtraData>>::operator!=(BSTArrayConstIterator<NiPointer<NiExtraData>> const &) const;
template NiExtraData * NiPointer<NiExtraData>::operator->() const;
template NiPointer<NiExtraData> const & BSTArrayConstIterator<NiPointer<NiExtraData>>::operator*() const;
template NiPointer<NiExtraData> & BSTArrayIterator<NiPointer<NiExtraData>>::operator*() const;
template BSTArrayConstIterator<NiPointer<NiExtraData>> & BSTArrayConstIterator<NiPointer<NiExtraData>>::operator++();
template BSTArrayIterator<NiPointer<NiExtraData>> & BSTArrayIterator<NiPointer<NiExtraData>>::operator++();
template unsigned int BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::Add(NiPointer<NiExtraData> const &);
template void BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::QAllocSize() const;
template void BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<NiPointer<NiExtraData>> BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<NiPointer<NiExtraData>> BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<NiPointer<NiExtraData>> BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<NiPointer<NiExtraData>> BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>::AppendTo<NiPointer<NiExtraData>, BSTArrayHeapAllocator>(BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator> &) const;
#endif
