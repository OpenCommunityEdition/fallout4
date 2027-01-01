// The inline functions and templates of headers that the original's compiler wrote out for PrecomputedNavmeshInfoPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobjectstat.h"

template void BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::ConstructItems<BSNavmeshInfo const *const &>(unsigned int, unsigned int, BSNavmeshInfo const *const &);
template unsigned int Find<BSNavmeshInfo const *, ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo const *>, BSScrapArrayAllocator, BSNavmeshInfo const *>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> const &, BSNavmeshInfo const *const &, unsigned int, ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo const *> const &);
template unsigned int Find<BSNavmeshInfo const *, BSScrapArrayAllocator, BSNavmeshInfo const *>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> const &, BSNavmeshInfo const *const &);
template TESObjectSTAT * GetFormAsTypeChecked<TESObjectSTAT>(TESForm *);
template BSScrapArray<BSNavmeshInfo const *>::BSScrapArray(unsigned int);
template BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSNavmeshInfo const *const & BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo const *>::operator()(BSNavmeshInfo const *const &, BSNavmeshInfo const *const &) const;
template unsigned int BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::Add(BSNavmeshInfo const *const &);
template unsigned int BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
