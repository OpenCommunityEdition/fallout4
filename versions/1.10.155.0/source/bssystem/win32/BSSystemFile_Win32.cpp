#include <windows.h>
#include "bssystem/bssystemfile.h"

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long adwError);

BSSystemFile::BSSystemFile(BSSystemFile &aRhs) : uiFlags(aRhs.uiFlags), hFile(aRhs.hFile) {
    aRhs.Invalidate();
}

BSSystemFile::BSSystemFile(BSSystemFile &&aRhs) : uiFlags(aRhs.uiFlags), hFile(aRhs.hFile) {
    aRhs.Invalidate();
}

BSSystemFile::ErrorCode BSSystemFile::DoReadAt(void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos,
    unsigned __int64 &auiRead) const {
    unsigned long dwBytesRead = 0;
    _OVERLAPPED ol;
    ol.Offset = auiPos;
    ol.OffsetHigh = auiPos >> 32;
    auiRead = 0;
    ol.hEvent = 0;
    BSSystemFile::ErrorCode eResult = EC_NONE;
    if (!ReadFile(hFile, apvBuffer, static_cast<unsigned long>(auiBytes), &dwBytesRead, &ol)) {
        unsigned long dwerror = GetLastError();
        if (dwerror == 997 && GetOverlappedResult(hFile, &ol, &dwBytesRead, 1)) {
            auiRead = dwBytesRead;
        } else {
            if (dwerror == 997)
                dwerror = GetLastError();
            if (dwerror == 38)
                auiRead = dwBytesRead;
            else
                eResult = BSTranslateFileError(dwerror);
        }
    } else {
        auiRead = dwBytesRead;
    }
    return eResult;
}

BSSystemFile::ErrorCode BSSystemFile::DoWriteAt(const void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos,
    unsigned __int64 &auiWrite) const {
    _OVERLAPPED ol;
    ol.Offset = auiPos;
    ol.OffsetHigh = auiPos >> 32;
    unsigned long dwBytesWrite = 0;
    auiWrite = 0;
    ol.hEvent = 0;
    BSSystemFile::ErrorCode eResult = EC_NONE;
    if (!WriteFile(hFile, apvBuffer, static_cast<unsigned long>(auiBytes), &dwBytesWrite, &ol)) {
        unsigned long dwerror = GetLastError();
        if (dwerror == 997 && GetOverlappedResult(hFile, &ol, &dwBytesWrite, 1)) {
            auiWrite = dwBytesWrite;
        } else {
            if (dwerror == 997)
                dwerror = GetLastError();
            eResult = BSTranslateFileError(dwerror);
        }
    } else {
        auiWrite = dwBytesWrite;
    }
    return eResult;
}

BSSystemFile::ErrorCode BSSystemFile::DoGetSize(unsigned __int64 &auiSize) const {
    _LARGE_INTEGER k_LARGE_INTEGER;
    if (GetFileSizeEx(hFile, &k_LARGE_INTEGER) != 0) {
        auiSize = k_LARGE_INTEGER.QuadPart;
        return EC_NONE;
    }
    auiSize = 0;
    return EC_FAILED;
}

BSSystemFile::ErrorCode BSSystemFile::DoFlush() const {
    return static_cast<BSSystemFile::ErrorCode>(FlushFileBuffers(hFile) ? 0 : 6);
}

void BSSystemFile::DoClose() {
    CloseHandle(hFile);
}

BSSystemFile::ErrorCode BSSystemFile::SetTime(const char *apcPath, const _FILETIME *apCreateTime, const _FILETIME *apAccessTime,
    const _FILETIME *apWriteTime) {
    BSSystemFile file(apcPath, AM_RDWR, OM_NONE, false, 0, false);
    unsigned int uiValue = file.uiFlags & 0x3FFFFFFF;
    if (!uiValue) {
        if (!SetFileTime(file.hFile, apCreateTime, apAccessTime, apWriteTime))
            uiValue = BSTranslateFileError(GetLastError());
    }
    return static_cast<ErrorCode>(uiValue);
}

void BSSystemFileAsyncFunctor::ExecuteUserCB(BSSystemFile::ErrorCode aeErrorCode, unsigned __int64 auiTransferred) {
    (*this)(aeErrorCode, auiTransferred);
    uiState = 1;
}

bool BSSystemFileAsyncFunctor::Test() {
    bool bresult = !uiState;
    if (!bresult) {
        if (GetCurrentThreadId() == RequestingThread && uiState == 1) {
            uiState = 0;
            bresult = true;
        }
    }
    return bresult;
}
