#include "bsresource/bsresourcearchive2.h"
#include "bsresource/bsresourceconstants.h"

namespace BSResource { namespace Archive2 {

ErrorCode ReaderStream::CreatePlatformContext() {
    return EC_UNSUPPORTED;
}

ErrorCode ReaderStream::PlatformRead(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 &arValue) const {
    arValue = 0;
    return EC_UNSUPPORTED;
}

ErrorCode ReaderStream::PlatformSeek(unsigned __int64 aiValue, unsigned __int64 &arValue) const {
    arValue = 0;
    return EC_UNSUPPORTED;
}

void ReaderStream::DestroyPlatformContext() {}

}}  // namespace BSResource::Archive2
