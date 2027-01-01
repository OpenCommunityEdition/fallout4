#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourceutil.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "sdk/umbra/interface/umbradefs.hpp"
#include "shared/misc/bgsgrassmanager.local.h"

namespace BSPrecomputedVisibility { namespace BSVisDB {

bool DBTraits::IsReleasable(const BSResource::ID &arID, const BSTSmartPointer<CellVisibilityData,
                            BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    return !arTSmartPointer || arTSmartPointer->QRefCount() == 1;
}

}}  // namespace BSPrecomputedVisibility::BSVisDB

BSPrecomputedVisibility::BSVisDB::NameContext::NameContext(const char *apNameText) : BSResource::NameContext(apNameText, "vis\\") {
}

namespace BSPrecomputedVisibility { namespace BSVisDB {

NameContext::~NameContext() {}

const BSResource::ID VisID(".uvd");

}}  // namespace BSPrecomputedVisibility::BSVisDB
