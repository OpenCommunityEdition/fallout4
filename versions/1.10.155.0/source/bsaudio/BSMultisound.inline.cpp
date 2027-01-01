// The inline functions and templates of headers that the original's compiler wrote out for BSMultisound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSMultisoundComponent;

#include "bsaudio/bsisounddescriptor.h"
#include "bsaudio/bsmultisound.h"
#include "bsaudio/bsmultisound.local.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.inl"

template BSScrapArray<AttenIndexPair>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<AttenIndexPair, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArrayConstIterator<BSMultisoundComponent>::BSTArrayConstIterator(BSMultisoundComponent const *);
template BSTArrayIterator<BSMultisoundComponent>::BSTArrayIterator(BSMultisoundComponent *);
template BSTArray<AttenIndexPair, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSMultisoundComponent>::~BSTArrayConstIterator();
template BSTArrayIterator<BSMultisoundComponent>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSMultisoundComponent>::operator!=(BSTArrayConstIterator<BSMultisoundComponent> const &) const;
template AttenIndexPair & BSTArray<AttenIndexPair, BSScrapArrayAllocator>::operator[](unsigned int);
template BSMultisoundComponent & BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSMultisoundComponent const & BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSISoundDescriptor::Resolution const & BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSMultisoundComponent & BSTArrayIterator<BSMultisoundComponent>::operator*() const;
template BSTArrayIterator<BSMultisoundComponent> & BSTArrayIterator<BSMultisoundComponent>::operator++();
template void BSTArray<AttenIndexPair, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<AttenIndexPair, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<AttenIndexPair, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTArray<AttenIndexPair, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<AttenIndexPair, 8>::Swap(AttenIndexPair *, AttenIndexPair *);
template BSTArrayIterator<BSMultisoundComponent> BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSMultisoundComponent> BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::end();
