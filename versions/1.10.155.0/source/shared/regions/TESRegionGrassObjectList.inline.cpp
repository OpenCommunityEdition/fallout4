// The inline functions and templates of headers that the original's compiler wrote out for TESRegionGrassObjectList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bssimplelist.h"
#include "shared/regions/tesregiongrassobject.h"

template BSSimpleList<TESRegionGrassObject *>::BSSimpleList(TESRegionGrassObject *const &);
template BSSimpleList<TESRegionGrassObject *>::BSSimpleList<TESRegionGrassObject *>();
template BSSimpleList<TESRegionGrassObject *>::~BSSimpleList<TESRegionGrassObject *>();
template void BSSimpleList<TESRegionGrassObject *>::AddTail(TESRegionGrassObject *const &, BSSimpleList<TESRegionGrassObject *> * (*)(TESRegionGrassObject *, void *), void *);
template TESRegionGrassObject *const & BSSimpleList<TESRegionGrassObject *>::GetItem() const;
template BSSimpleList<TESRegionGrassObject *> * BSSimpleList<TESRegionGrassObject *>::GetNext() const;
template bool BSSimpleList<TESRegionGrassObject *>::IsEmpty() const;
template bool BSSimpleList<TESRegionGrassObject *>::IsInList(TESRegionGrassObject *const &) const;
