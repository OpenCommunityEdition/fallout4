// The inline functions and templates of headers that the original's compiler wrote out for BGSLoadedReferenceCollection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSLoadedReferenceCollection;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) NiPoint3;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"

template void BGSInventoryList::ForEach<FindObjectIterator>(FindObjectIterator &) const;
template LoadedReferenceMap *&& std::move<LoadedReferenceMap *&>(LoadedReferenceMap *&);
template BSScrapArray<LoadedReferenceMap *>::BSScrapArray(unsigned int);
template BSScrapArray<FindObjectIterator::ObjectData>::BSScrapArray();
template BSTArray<LoadedReferenceMap *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<LoadedReferenceMap *>::BSTArrayConstIterator(LoadedReferenceMap *const *);
template BSTArrayIterator<LoadedReferenceMap *>::BSTArrayIterator(LoadedReferenceMap **);
template BSTArray<LoadedReferenceMap *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<LoadedReferenceMap *>::~BSTArrayConstIterator();
template BSTArrayIterator<LoadedReferenceMap *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<LoadedReferenceMap *>::operator!=(BSTArrayConstIterator<LoadedReferenceMap *> const &) const;
template FindObjectIterator::ObjectData & BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int BSTArray<LoadedReferenceMap *, BSScrapArrayAllocator>::Add(LoadedReferenceMap *&&);
template unsigned int BSTArray<LoadedReferenceMap *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<LoadedReferenceMap *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<LoadedReferenceMap *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template LoadedReferenceMap *& BSTArray<LoadedReferenceMap *, BSScrapArrayAllocator>::GetFirst();
template bool BSTArray<LoadedReferenceMap *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayIterator<LoadedReferenceMap *> BSTArray<LoadedReferenceMap *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<LoadedReferenceMap *> BSTArray<LoadedReferenceMap *, BSScrapArrayAllocator>::end();
