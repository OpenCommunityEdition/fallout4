// The inline functions and templates of headers that the original's compiler wrote out for MagicSystem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSEquipSlot;

#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/tesforms/character/bgsequipslot.h"

template void BSTArray<char const * (*)(), BSTArrayHeapAllocator>::ConstructItems<char const * (*const &)()>(unsigned int, unsigned int, char const * (*const &)());
template BSTArray<char const * (*)(), BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSEquipSlot *>::BSTArrayConstIterator(BGSEquipSlot *const *);
template BSTArray<char const * (*)(), BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSEquipSlot *>::~BSTArrayConstIterator();
template bool BSTArrayConstIterator<BGSEquipSlot *>::operator!=(BSTArrayConstIterator<BGSEquipSlot *> const &) const;
template BGSEquipSlot *const & BSTArrayConstIterator<BGSEquipSlot *>::operator*() const;
template BSTArrayConstIterator<BGSEquipSlot *> & BSTArrayConstIterator<BGSEquipSlot *>::operator++();
template BSStringT<char, -1, ::DynamicMemoryManagementPol> & BSStringT<char, -1, ::DynamicMemoryManagementPol>::operator+=(BSStringT<char, -1, ::DynamicMemoryManagementPol> const &);
template unsigned int BSTArray<char const * (*)(), BSTArrayHeapAllocator>::Add(char const * (*const &)());
template unsigned int BSTArray<char const * (*)(), BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<char const * (*)(), BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<char const * (*)(), BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTArrayConstIterator<BGSEquipSlot *> BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BGSEquipSlot *> BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator>::end() const;
