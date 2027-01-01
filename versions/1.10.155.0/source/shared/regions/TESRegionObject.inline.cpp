// The inline functions and templates of headers that the original's compiler wrote out for TESRegionObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESRegionObject;

#include "bscore/bssimplelist.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/regions/tesregionobject.h"

template TESRegionObject *const & BSSimpleList<TESRegionObject *>::GetItem() const;
template BSSimpleList<TESRegionObject *> * BSSimpleList<TESRegionObject *>::GetNext() const;
