// The inline functions and templates of headers that the original's compiler wrote out for BSMasterParticleSystem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/niparticles.h"

template BSTArray<NiParticles *, BSTArrayHeapAllocator>::BSTArray<NiParticles *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NiParticles *>::BSTArrayConstIterator(NiParticles *const *);
template BSTArray<NiParticles *, BSTArrayHeapAllocator>::~BSTArray<NiParticles *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NiParticles *>::~BSTArrayConstIterator<NiParticles *>();
template bool BSTArrayConstIterator<NiParticles *>::operator!=(BSTArrayConstIterator<NiParticles *> const &) const;
template NiParticles *const & BSTArrayConstIterator<NiParticles *>::operator*() const;
template BSTArrayConstIterator<NiParticles *> & BSTArrayConstIterator<NiParticles *>::operator++();
template unsigned int BSTArray<NiParticles *, BSTArrayHeapAllocator>::Add(NiParticles *&&);
template unsigned int BSTArray<NiParticles *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiParticles *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiParticles *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiParticles *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiParticles *, BSTArrayHeapAllocator>::SetAt(unsigned int, NiParticles *const &);
template bool BSTArray<NiParticles *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<NiParticles *> BSTArray<NiParticles *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<NiParticles *> BSTArray<NiParticles *, BSTArrayHeapAllocator>::end() const;
