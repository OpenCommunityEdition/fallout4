// The inline functions and templates of headers that the original's compiler wrote out for TESRegionDataList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bssimplelist.h"
#include "shared/regions/tesregiondata.h"

template BSSimpleList<TESRegionData *>::BSSimpleList(TESRegionData *const &);
template BSSimpleList<TESRegionData *>::BSSimpleList<TESRegionData *>();
template BSSimpleList<TESRegionData *>::~BSSimpleList<TESRegionData *>();
template void BSSimpleList<TESRegionData *>::AddHead(TESRegionData *const &, BSSimpleList<TESRegionData *> * (*)(TESRegionData *, void *), void *);
template bool BSSimpleList<TESRegionData *>::IsEmpty() const;
template bool BSSimpleList<TESRegionData *>::IsInList(TESRegionData *const &) const;
template unsigned int BSSimpleList<TESRegionData *>::ItemsInList() const;
