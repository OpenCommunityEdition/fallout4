#include "bsplatform/bsentitlement.h"

BSPlatform::BSEntitlement::BSEntitlement() : iEntitlementId(0), iMappingId(0), eStatus(NONE), sName(""), sDescription("") {
}

namespace BSPlatform {

void BSEntitlement::Clear() {
    eStatus = NONE;
    iEntitlementId = 0;
    iMappingId = 0;
    sName.Set("", 0);
    sDescription.Set("", 0);
}

}  // namespace BSPlatform
