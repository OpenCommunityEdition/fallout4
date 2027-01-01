// The inline functions and templates of headers that the original's compiler wrote out for TESRegionPointList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESRegionPointList;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bssimplelist.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/regions/tesregionpoint.h"
#include "shared/regions/tesregionpointlist.h"

template BSSimpleList<TESRegionPoint *>::BSSimpleList(TESRegionPoint *const &);
template BSSimpleList<TESRegionPoint *>::BSSimpleList();
template BSSimpleList<TESRegionPoint *>::~BSSimpleList();
template void BSSimpleList<TESRegionPoint *>::AddHead(TESRegionPoint *const &, BSSimpleList<TESRegionPoint *> * (*)(TESRegionPoint *, void *), void *);
template TESRegionPoint *const & BSSimpleList<TESRegionPoint *>::GetItem() const;
template BSSimpleList<TESRegionPoint *> * BSSimpleList<TESRegionPoint *>::GetNext() const;
template bool BSSimpleList<TESRegionPoint *>::IsEmpty() const;
template bool BSSimpleList<TESRegionPoint *>::IsInList(TESRegionPoint *const &) const;
template void BSSimpleList<TESRegionPoint *>::SetItem(TESRegionPoint *const &);
template void BSSimpleList<TESRegionPoint *>::SetNext(BSSimpleList<TESRegionPoint *> *);
