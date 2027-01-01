// The inline functions and templates of headers that the original's compiler wrote out for BSFaceGenManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAVObject;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/tesnpc.h"

template BSTArrayConstIterator<TESNPC *>::BSTArrayConstIterator(TESNPC *const *);
template BSTArrayConstIterator<TESNPC *>::~BSTArrayConstIterator<TESNPC *>();
template bool BSTArrayConstIterator<TESNPC *>::operator!=(BSTArrayConstIterator<TESNPC *> const &) const;
template TESNPC *const & BSTArrayConstIterator<TESNPC *>::operator*() const;
template BSTArrayConstIterator<TESNPC *> & BSTArrayConstIterator<TESNPC *>::operator++();
template unsigned int BSTArray<TESNPC *, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<TESNPC *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayConstIterator<BGSHeadPart *> BSTArray<BGSHeadPart *, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<TESNPC *> BSTArray<TESNPC *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BGSHeadPart *> BSTArray<BGSHeadPart *, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<TESNPC *> BSTArray<TESNPC *, BSTArrayHeapAllocator>::end() const;
