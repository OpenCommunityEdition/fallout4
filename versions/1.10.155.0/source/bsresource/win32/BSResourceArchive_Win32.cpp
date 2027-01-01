#include "bsresource/bsresourcearchive2.h"
#include "bsresource/bsresourceconstants.h"
#ifdef BETAVERSION
#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "Win32\\BSResourceArchive_Win32.cpp"
#endif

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

#ifdef BETAVERSION
void UnitTestBSResourceArchive_FullDecompPlatform(void *apBuffer, unsigned __int64 aiValue, void *apBuffer2, unsigned __int64 aiValue2) {
    BSASSERT(62, false, "This should not be called on Win32");
}
#endif
