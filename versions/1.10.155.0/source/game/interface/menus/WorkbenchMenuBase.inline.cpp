// The inline functions and templates of headers that the original's compiler wrote out for WorkbenchMenuBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/bgsperk.h"

template void BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<BGSPerk *, unsigned int> const &>(unsigned int, unsigned int, BSTTuple<BGSPerk *, unsigned int> const &);
template bool BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::CopyTo<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator> &) const;
template BGSPerk *&& std::move<BGSPerk *&>(BGSPerk *&);
template BSTTuple<BGSPerk *, unsigned int> && std::move<BSTTuple<BGSPerk *, unsigned int> &>(BSTTuple<BGSPerk *, unsigned int> &);
template BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>();
template BSTTuple<BGSPerk *, unsigned int>::BSTTuple(BSTTuple<BGSPerk *, unsigned int> &&);
template BSTTuple<BGSPerk *, unsigned int>::BSTTuple(BGSPerk *const &, unsigned int const &);
template BSTTuple<BGSPerk *, unsigned int>::BSTTuple(BSTTuple<BGSPerk *, unsigned int> const &);
template BSTTuple<BGSPerk *, unsigned int>::BSTTuple<BGSPerk *, unsigned int>();
template BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>();
template BSTTuple<BGSPerk *, unsigned int> & BSTTuple<BGSPerk *, unsigned int>::operator=(BSTTuple<BGSPerk *, unsigned int> const &);
template BSTTuple<BGSPerk *, unsigned int> & BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::Add(BSTTuple<BGSPerk *, unsigned int> &&);
template unsigned int BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::Add(BSTTuple<BGSPerk *, unsigned int> const &);
template unsigned int BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template TESForm *& BSTArray<TESForm *, BSTArrayHeapAllocator>::GetLast();
template unsigned int BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::QAllocSize() const;
template void BSTArray<TESForm *, BSTArrayHeapAllocator>::RemoveLast();
template void BSTTuple<BGSPerk *, unsigned int>::Set(BSTTuple<BGSPerk *, unsigned int> const &);
template bool BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
