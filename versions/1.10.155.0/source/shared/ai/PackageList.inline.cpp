// The inline functions and templates of headers that the original's compiler wrote out for PackageList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bssimplelist.h"
#include "shared/ai/package.h"

template BSSimpleList<TESPackage *>::BSSimpleList(TESPackage *const &);
template BSSimpleList<TESPackage *>::BSSimpleList<TESPackage *>();
template BSSimpleList<TESPackage *>::~BSSimpleList<TESPackage *>();
template void BSSimpleList<TESPackage *>::AddHead(TESPackage *const &, BSSimpleList<TESPackage *> * (*)(TESPackage *, void *), void *);
template void BSSimpleList<TESPackage *>::AddTail(TESPackage *const &, BSSimpleList<TESPackage *> * (*)(TESPackage *, void *), void *);
template TESPackage *const & BSSimpleList<TESPackage *>::GetItem() const;
template BSSimpleList<TESPackage *> * BSSimpleList<TESPackage *>::GetNext() const;
template bool BSSimpleList<TESPackage *>::IsEmpty() const;
template bool BSSimpleList<TESPackage *>::IsInList(TESPackage *const &) const;
template void BSSimpleList<TESPackage *>::SetItem(TESPackage *const &);
