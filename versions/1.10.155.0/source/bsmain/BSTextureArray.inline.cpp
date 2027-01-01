// The inline functions and templates of headers that the original's compiler wrote out for BSTextureArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsresource/bsresourceid.h"

template BSResource::ID & BSTArray<BSResource::ID, BSTArrayHeapAllocator>::operator[](unsigned int);
template void BSTArray<BSResource::ID, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template bool BSTArray<BSResource::ID, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<BSResource::ID> BSTArray<BSResource::ID, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSResource::ID> BSTArray<BSResource::ID, BSTArrayHeapAllocator>::end() const;
