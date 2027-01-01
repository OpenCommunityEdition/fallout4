#include "bsresource/win32/bsresource_win32.local.h"

namespace BSResource { namespace {

CacheDrive *DefaultLocationData::QCacheDrive() const {
    return pCacheDriveLocation;
}

}}  // namespace BSResource
