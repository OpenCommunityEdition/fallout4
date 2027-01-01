#include "bssystem/bssystemfile.h"

BSSystemFileAsyncFunctor::~BSSystemFileAsyncFunctor() {
}

void BSSystemFileAsyncFunctor::operator()(BSSystemFile::ErrorCode __formal, unsigned __int64 __formal_) {
}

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
    unsigned __int64 uiPos;
    BSSystemFile::ErrorCode eResult = const_cast<BSSystemFile *>(this)->DoSeek(-auiBytes, SM_END, uiPos);
    if (eResult == EC_NONE)
        eResult = const_cast<BSSystemFile *>(this)->DoSetEndOfFile();
    return eResult;
}

void BSSystemFile::Invalidate() {
    uiFlags = 1;
    InvalidateFile();
}
