#include <windows.h>
#include "bscore/bscriticalsection.h"
#include "bssystem/bssystemfile.h"

static BSCriticalSection ErrorCallbackLock;

namespace {

BSCriticalSection ErrorCallbackLock;

}  // namespace

BSSystemFileAsyncFunctor::~BSSystemFileAsyncFunctor() {}

void BSSystemFileAsyncFunctor::operator()(BSSystemFile::ErrorCode aeErrorCode, unsigned __int64 aiValue) {}

BSSystemFile::BSSystemFile(const char *apName, BSSystemFile::AccessMode aeAccessMode, BSSystemFile::OpenMode aeOpenMode,
    bool abAllowAsync, unsigned __int64 aInitialSizeHint, bool abAllowNoSystemCache) {
    uiFlags = (abAllowAsync << 1 | abAllowNoSystemCache) << 30;
    BSSystemFile::ErrorCode eValue = DoOpen(apName, aeAccessMode, aeOpenMode, aInitialSizeHint);
    uiFlags = uiFlags & 0x80000000 | eValue;
}

BSSystemFile::~BSSystemFile() {
    DoClose();
}

BSSystemFile::ErrorCode BSSystemFile::DoTruncate(unsigned __int64 auiBytes) const {
    unsigned __int64 uiValue;
    BSSystemFile::ErrorCode eDoSeek = DoSeek(-auiBytes, SM_END, uiValue);
    if (eDoSeek == EC_NONE)
        return DoSetEndOfFile();
    return eDoSeek;
}

void BSSystemFile::SetErrorCallback(bool (*apErrorCallback)(const char *, BSSystemFile::FileOperation, int)) {
    spErrorCallback = apErrorCallback;
}



void BSSystemFile::Invalidate() {
    uiFlags = 1;
    InvalidateFile();
}

#ifdef BETAVERSION
const char *BSSystemFile::GetFileName() const {
    return cFileNameA;
}
#endif
