// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedurePlayIdle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/tesidleform.h"

template BGSAction * GetFormAsTypeChecked<BGSAction>(TESForm *);
template bool BGSLoadGameBuffer::LoadFormID<TESIdleForm const>(TESIdleForm const *&);
template BSScrapArray<unsigned int>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<unsigned int, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArrayConstIterator<unsigned int>::BSTArrayConstIterator(unsigned int const *);
template BSTArrayIterator<unsigned int>::BSTArrayIterator(unsigned int *);
template BSTArray<unsigned int, BSScrapArrayAllocator>::~BSTArray<unsigned int, BSScrapArrayAllocator>();
template BSTArrayConstIterator<unsigned int>::~BSTArrayConstIterator<unsigned int>();
template BSTArrayIterator<unsigned int>::~BSTArrayIterator<unsigned int>();
template bool BSTArrayConstIterator<unsigned int>::operator!=(BSTArrayConstIterator<unsigned int> const &) const;
template unsigned int & BSTArray<unsigned int, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int & BSTArrayIterator<unsigned int>::operator*() const;
template BSTArrayIterator<unsigned int> & BSTArrayIterator<unsigned int>::operator++();
template void BSTArray<unsigned int, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<unsigned int, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<unsigned int, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<unsigned int, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<unsigned int, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTArray<unsigned int, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSScrapArrayAllocator>::end();
