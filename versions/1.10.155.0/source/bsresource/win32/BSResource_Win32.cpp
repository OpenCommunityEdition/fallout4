#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourceloosefiles.h"
#include "bsresource/win32/bsresource_win32.local.h"

namespace BSResource { namespace {

Location *DefaultLocationData::QLocation() const {
    return pExeLocation;
}

Location *DefaultLocationData::QWorkingDirLocation() const {
    return pWorkingDirLocation;
}

CacheDrive *DefaultLocationData::QCacheDrive() const {
    return pCacheDriveLocation;
}

}}  // namespace BSResource

namespace BSResource {

void GetCacheDrive(CacheDrive *&arpCacheDrive) {
    arpCacheDrive = DefaultLocationData::QInstance().QCacheDrive();
}

unsigned int QPathSeparator() {
    return 92;
}

}  // namespace BSResource
