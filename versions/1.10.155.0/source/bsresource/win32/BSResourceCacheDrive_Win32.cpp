#include "bsresource/bsresourcecachedrive.h"

namespace BSResource {

bool CacheDrive::SetupDrive(bool abValue) {
    return false;
}

bool CacheDrive::GetShouldValidate(unsigned __int64 aiValue) {
    return false;
}

void CacheDrive::PostValidate(unsigned __int64 aiValue) {}

void CacheDrive::FlushCache() {}

}  // namespace BSResource
