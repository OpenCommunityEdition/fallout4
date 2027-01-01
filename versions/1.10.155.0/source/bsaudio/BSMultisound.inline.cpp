// The inline functions and templates of headers that the original's compiler wrote out for BSMultisound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsaudio/bsisounddescriptor.h"
#include "bsaudio/bsmultisound.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"

template BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArrayConstIterator<BSMultisoundComponent>::BSTArrayConstIterator(BSMultisoundComponent const *);
template BSTArrayIterator<BSMultisoundComponent>::BSTArrayIterator(BSMultisoundComponent *);
template BSTArrayConstIterator<BSMultisoundComponent>::~BSTArrayConstIterator<BSMultisoundComponent>();
template BSTArrayIterator<BSMultisoundComponent>::~BSTArrayIterator<BSMultisoundComponent>();
template bool BSTArrayConstIterator<BSMultisoundComponent>::operator!=(BSTArrayConstIterator<BSMultisoundComponent> const &) const;
template BSMultisoundComponent & BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSMultisoundComponent const & BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSISoundDescriptor::Resolution const & BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSMultisoundComponent & BSTArrayIterator<BSMultisoundComponent>::operator*() const;
template BSTArrayIterator<BSMultisoundComponent> & BSTArrayIterator<BSMultisoundComponent>::operator++();
template bool BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template BSTArrayIterator<BSMultisoundComponent> BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSMultisoundComponent> BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::end();
