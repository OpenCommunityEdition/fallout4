// The inline functions and templates of headers that the original's compiler wrote out for TESRegionObjectList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bssimplelist.h"
#include "shared/regions/tesregionobject.h"

template BSSimpleList<TESRegionObject *>::BSSimpleList(TESRegionObject *const &);
template BSSimpleList<TESRegionObject *>::BSSimpleList<TESRegionObject *>();
template BSSimpleList<TESRegionObject *>::~BSSimpleList<TESRegionObject *>();
template void BSSimpleList<TESRegionObject *>::AddTail(TESRegionObject *const &, BSSimpleList<TESRegionObject *> * (*)(TESRegionObject *, void *), void *);
template bool BSSimpleList<TESRegionObject *>::IsEmpty() const;
template bool BSSimpleList<TESRegionObject *>::IsInList(TESRegionObject *const &) const;
template void BSSimpleList<TESRegionObject *>::SetItem(TESRegionObject *const &);
template void BSSimpleList<TESRegionObject *>::SetNext(BSSimpleList<TESRegionObject *> *);
