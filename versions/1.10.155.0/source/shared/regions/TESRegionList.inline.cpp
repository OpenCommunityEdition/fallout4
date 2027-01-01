// The inline functions and templates of headers that the original's compiler wrote out for TESRegionList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESRegionData;

#include "bscore/bssimplelist.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/regions/tesregion.h"
#include "shared/regions/tesregiondata.h"

template BSSimpleList<TESRegion *>::BSSimpleList();
template BSSimpleList<TESRegion *>::~BSSimpleList();
template TESRegion *const & BSSimpleList<TESRegion *>::GetItem() const;
template BSSimpleList<TESRegion *> * BSSimpleList<TESRegion *>::GetNext() const;
template bool BSSimpleList<TESRegion *>::IsEmpty() const;
template bool BSSimpleList<TESRegion *>::IsInList(TESRegion *const &) const;
template unsigned int BSSimpleList<TESRegion *>::ItemsInList() const;
