#include "bsresource/bsresourceid.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/misc/bgsgrassmanager.local.h"

namespace BSPrecomputedVisibility { namespace BSVisDB {

bool DBTraits::IsReleasable(const BSResource::ID &arID, const BSTSmartPointer<CellVisibilityData,
                            BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    return !arTSmartPointer || arTSmartPointer->QRefCount() == 1;
}

NameContext::~NameContext() {}

}}  // namespace BSPrecomputedVisibility::BSVisDB
