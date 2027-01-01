#include <windows.h>
#include "bssystem/bssystemfile.h"

BSSystemFile::BSSystemFile(BSSystemFile &aRhs) {
    uiFlags = aRhs.uiFlags;
    hFile = aRhs.hFile;
    aRhs.Invalidate();
}

BSSystemFile::BSSystemFile(BSSystemFile &&aRhs) {
    uiFlags = aRhs.uiFlags;
    hFile = aRhs.hFile;
    aRhs.Invalidate();
}

BSSystemFile::ErrorCode BSSystemFile::DoFlush() const {
    return static_cast<BSSystemFile::ErrorCode>(FlushFileBuffers(hFile) ? 0 : 6);
}

void BSSystemFile::DoClose() {
    CloseHandle(hFile);
}

void BSSystemFileAsyncFunctor::ExecuteUserCB(BSSystemFile::ErrorCode aeErrorCode, unsigned __int64 auiTransferred) {
    (*this)(aeErrorCode, auiTransferred);
    uiState = 1;
}

bool BSSystemFileAsyncFunctor::Test() {
    bool bresult = uiState == 0;
    if (!bresult) {
        if (GetCurrentThreadId() == RequestingThread && uiState == 1) {
            uiState = 0;
            bresult = true;
        }
    }
    return bresult;
}
