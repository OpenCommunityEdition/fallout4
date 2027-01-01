#include <string.h>
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nifile.h"
#include "gamebryo/corelibs/nisystem/nipath.h"

NiFile *NiFile::GetFile(const char *pcName, NiFile::OpenMode eMode, unsigned int uiSize) {
    return ms_pfnFileCreateFunc(pcName, eMode, uiSize);
}

NiFile *NiFile::DefaultFileCreateFunc(const char *pcName, NiFile::OpenMode eMode, unsigned int uiSize) {
    return new NiFile(pcName, eMode, uiSize);
}

void NiFile::SetFileCreateFunc(NiFile * (*pfnFunc)(const char *, NiFile::OpenMode, unsigned int)) {
    if (!pfnFunc)
        pfnFunc = DefaultFileCreateFunc;
    ms_pfnFileCreateFunc = pfnFunc;
}

bool NiFile::Access(const char *pcName, NiFile::OpenMode eMode) {
    return ms_pfnFileAccessFunc(pcName, eMode);
}

bool NiFile::DefaultFileAccessFunc(const char *pcName, NiFile::OpenMode eMode) {
    NiFile kFile(pcName, eMode, 0);
    bool open = kFile.m_bGood;
    return open;
}

void NiFile::SetFileAccessFunc(bool (*pfnFunc)(const char *, NiFile::OpenMode)) {
    if (!pfnFunc)
        pfnFunc = DefaultFileAccessFunc;
    ms_pfnFileAccessFunc = pfnFunc;
}

NiFile::operator bool() const {
    return m_bGood;
}

void NiFile::Seek(__int64 iNumBytes) {
    Seek(iNumBytes, ms_iSeekCur);
}

bool NiFile::CreateDirectoryA(const char *pcDirName) {
    return ms_pfnCreateDirFunc(pcDirName);
}

void NiFile::SetCreateDirectoryFunc(bool (*pfnFunc)(const char *)) {
    bool (*pData)(const char *) = pfnFunc;
    if (!pfnFunc)
        pData = DefaultCreateDirectoryFunc;
    ms_pfnCreateDirFunc = pData;
}

bool NiFile::DirectoryExists(const char *pcDirName) {
    return ms_pfnDirExistsFunc(pcDirName);
}

void NiFile::SetDirectoryExistsFunc(bool (*pfnFunc)(const char *)) {
    bool (*pData)(const char *) = pfnFunc;
    if (!pfnFunc)
        pData = DefaultDirectoryExistsFunc;
    ms_pfnDirExistsFunc = pData;
}

bool NiFile::CreateDirectoryRecursive(const char *pcFullPath) {
    if (ms_pfnDirExistsFunc(pcFullPath))
        return true;
    if (strlen(pcFullPath) > 260)
        return false;
    char acFullPathCopy[260];
    BSstrcpy(acFullPathCopy, 260, pcFullPath);
    NiPath::Standardize(acFullPathCopy);
    unsigned int uiStart = 0;
    if (acFullPathCopy[1] == ':')
        uiStart = 2;
    while (uiStart < 260 && (acFullPathCopy[uiStart] == '\\' || acFullPathCopy[uiStart] == '/'))
        ++uiStart;
    for (unsigned int ui = uiStart; ui < 260; ++ui) {
        char cCurChar = acFullPathCopy[ui];
        if (cCurChar == '/' || cCurChar == '\\') {
            acFullPathCopy[ui] = '\0';
            if (!ms_pfnDirExistsFunc(acFullPathCopy)) {
                if (!ms_pfnCreateDirFunc(acFullPathCopy))
                    return false;
            }
            acFullPathCopy[ui] = cCurChar;
        }
    }
    if (ms_pfnDirExistsFunc(acFullPathCopy) || ms_pfnCreateDirFunc(acFullPathCopy))
        return true;
    return false;
}

char *NiFile::GetBuffer() {
    return m_pBuffer;
}

void NiFile::GetBufferInfo(NiBinaryStream::BufferInfo &aInfo) {
    aInfo.pvBuffer = m_pBuffer;
    aInfo.uiTotalSize = GetFileSize();
    aInfo.uiBufferAllocSize = m_uiBufferAllocSize;
    aInfo.uiBufferReadSize = m_uiBufferReadSize;
    aInfo.uiBufferPos = m_uiPos;
    aInfo.uiStreamPos = GetPosition();
}
