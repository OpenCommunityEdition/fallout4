#include <string.h>
#include "bscore/bsstring.h"
#include "bssystem/archive.h"
#include "bssystem/bsarchive.h"
#include "bssystem/bsfile.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

unsigned int FindTexturePathOffset(const char *apPath, bool abStripTexture) {
    const char * pp = apPath;
    if (apPath[1] == ':')
        pp = &apPath[3];
    if (*pp == '\\')
        ++pp;
    if (_strnicmp(pp, "data\\", 5) == 0)
        pp += 5;
    if (abStripTexture) {
        if (_strnicmp(pp, "textures\\", 9) == 0)
            pp += 9;
    }
    return pp - apPath;
}

void StandardizeModelPath(const char *apFileName, char *apStandardizedFileName, unsigned __int64 auiOutSize) {
    unsigned __int64 ilength = strlen(apFileName);
    if (ilength > 3 && !_stricmp(&apFileName[ilength - 3], "spt")) {
        strcpy_s(apStandardizedFileName, auiOutSize, "Trees");
        strcat_s(apStandardizedFileName, auiOutSize, apFileName);
    } else if (_strnicmp(apFileName, "meshes\\", 7)) {
        strcpy_s(apStandardizedFileName, auiOutSize, "meshes\\");
        strcat_s(apStandardizedFileName, auiOutSize, apFileName);
    } else {
        strcpy_s(apStandardizedFileName, auiOutSize, apFileName);
    }
}

void StandardizeDataPath(const char *apFileName, char *apStandardizedFileName, unsigned __int64 auiOutSize) {
    unsigned __int64 length = strlen(apFileName);
    const char * source = apFileName;
    if (length > 3 && apFileName[1] == ':')
        source += 3;
    if (_strnicmp(source, "data\\", 5) == 0)
        source += 5;
    strcpy_s(apStandardizedFileName, auiOutSize, source);
}

bool ArchiveManager::OutputProfileStats(char *apFileName) {
    return false;
}

void ArchiveManager::SetRuntimeCollisions(bool abCheckRuntimeCollisions) {
    bCheckRuntimeCollisions = abCheckRuntimeCollisions;
}

void ArchiveManager::SetRetainTables(int aiDirString, int aiFileString, int aiFileOffset) {
    iRetainDirectoryStringTable = aiDirString;
    iRetainFilenameStringTable = aiFileString;
    iRetainFilenameOffsetTable = aiFileOffset;
}

void ArchiveManager::SetStartupFinished() {
    uiArchiveFileBufferSizeS = 0x20000;
}

bool ArchiveManager::CloseArchive(Archive *apArchiveName) {
    return RemoveArchive(apArchiveName);
}

bool ArchiveManager::WildCardMatch(const char *apSearchName, BSHash *apHash) {
    BSHash hash(apSearchName, BSHash::HASH_FILENAME);
    return apHash->WildCardCompare(hash) == 0;
}

bool Archive::FindFile(BSHash &arDirectoryHash, BSHash &arFileNameHash, unsigned __int64 &aruiDirectoryIndex,
    unsigned __int64 &aruiFileIndex, const char *apFileName) {
    bool r0 = FindDirectory(arDirectoryHash, aruiDirectoryIndex, apFileName);
    unsigned __int64 uiValue = r0;
    if (r0) {
        bool r1 = FindFileInDirectory(aruiDirectoryIndex, arFileNameHash, aruiFileIndex, apFileName, false);
        if (r1)
            return true;
        uiValue = r1;
    }
    return false;
}

void ArchiveFile::Seek(__int64 aiOffset) {
    Seek(aiOffset, 1);
}

unsigned __int64 ArchiveFile::GetSize() {
    return uiFileSize;
}

unsigned __int64 ArchiveFile::DoRead(void *apReadBuffer, unsigned __int64 auiByteCount) {
    if (uiTrueFilePos + auiByteCount > uiFileSize) {
        if (uiTrueFilePos > uiFileSize) {
            uiTrueFilePos = uiFileSize;
            auiByteCount = 0;
        } else {
            auiByteCount = uiFileSize - uiTrueFilePos;
        }
    }
    unsigned __int64 uibytesRead = ReadFromBuffer(apReadBuffer, auiByteCount);
    uiTrueFilePos += uibytesRead;
    return uibytesRead;
}

unsigned __int64 ArchiveFile::DoWrite(const void *__formal, unsigned __int64 __formal_) {
    return 0;
}

bool ArchiveFile::Exist() {
    return spArchive != 0;
}

void CompressedArchiveFile::Seek(__int64 aiOffset) {
    Seek(aiOffset, 1);
}

void CompressedArchiveFile::Seek(__int64 aiOffset, int aiSeekFlags) {
    m_uiAbsoluteCurrentPos += DoRead(0, aiOffset);
}

unsigned __int64 CompressedArchiveFile::GetSize() {
    return uiUncompressedFileSize;
}

unsigned __int64 CompressedArchiveFile::GetFileSize() const {
    return uiUncompressedFileSize;
}

unsigned __int64 CompressedArchiveFile::DoRead(void *apReadBuffer, unsigned __int64 auiByteCount) {
    return StandardReadF(apReadBuffer, auiByteCount);
}

unsigned __int64 CompressedArchiveFile::ReadString(BSStringT<wchar_t, -1, DynamicMemoryManagementPol> &__formal,
    unsigned __int64 __formal_) {
    return 0;
}

unsigned __int64 CompressedArchiveFile::ReadString(BSStringT<char, -1, DynamicMemoryManagementPol> &__formal, unsigned __int64 __formal_) {
    return 0;
}

unsigned __int64 CompressedArchiveFile::DoWrite(const void *__formal, unsigned __int64 __formal_) {
    return 0;
}

bool CompressedArchiveFile::Exist() {
    return spArchive != 0;
}
