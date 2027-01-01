#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "bscore/bscriticalsection.h"
#include "bscore/bsstring.h"
#include "bscore/memorymanager.h"
#include "bssystem/archive.h"
#include "bssystem/bsarchive.h"
#include "bssystem/bsfile.h"
#include "bssystem/bssystemenums.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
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
    unsigned __int64 ilength = BSstrlen(apFileName);
    if (ilength > 3 && !BSstricmp(&apFileName[ilength - 3], "spt")) {
        BSstrcpy(apStandardizedFileName, auiOutSize, "Trees");
        BSstrcat(apStandardizedFileName, auiOutSize, apFileName);
    } else if (_strnicmp(apFileName, "meshes\\", 7)) {
        BSstrcpy(apStandardizedFileName, auiOutSize, "meshes\\");
        BSstrcat(apStandardizedFileName, auiOutSize, apFileName);
    } else {
        BSstrcpy(apStandardizedFileName, auiOutSize, apFileName);
    }
}

void StandardizeDataPath(const char *apFileName, char *apStandardizedFileName, unsigned __int64 auiOutSize) {
    unsigned __int64 length = BSstrlen(apFileName);
    const char *source = apFileName;
    if (length > 3 && apFileName[1] == ':')
        source += 3;
    if (!BSstrnicmp(source, "data\\", 5))
        source += 5;
    BSstrcpy(apStandardizedFileName, auiOutSize, source);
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

void ArchiveManager::Shutdown() {
    char *first = sArchiveInvalidationFile;
    if (first)
        delete[] first;
    char *second = sMasterArchiveList;
    if (second)
        delete[] second;
}

void ArchiveManager::SetStartupFinished() {
    uiArchiveFileBufferSizeS = 0x20000;
}

bool ArchiveManager::CloseArchive(Archive *apArchiveName) {
    return RemoveArchive(apArchiveName);
}

bool ArchiveManager::FindFile(const char *apFileName, ARCHIVE_TYPE aeArchiveType) {
    return GetArchiveForFile(apFileName, aeArchiveType) != 0;
}

BSFileEntry *ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSHash &arDirectoryHash, BSHash &arFileNameHash,
    const char *apFileName) {
    __int64 i = aeArchiveTypeIndex;
    NiPointer<Archive> *entry = &spMasterArchives[0][i];
    if (!*entry)
        entry = &spMasterArchives[0][9 + i];
    Archive *slot = *entry;
    BSFileEntry *pentry = 0;
    if (slot) {
        slot->IncRefCount();
        pentry = slot->GetFileEntryForFile(arDirectoryHash, arFileNameHash, apFileName);
        slot->DecRefCount();
    }
    return pentry;
}

ARCHIVE_TYPE ArchiveManager::GetArchiveTypeFromFileExtension(const char *apExtension) {
    unsigned int ioffset = 0;
    unsigned int iupperBound = 29;
    if (*apExtension == '.') {
        ++apExtension;
    } else if (apExtension[1] == '.')
        apExtension += 2;
    unsigned int icurrent;
    unsigned int ilowerBound;
    int icompare;
    do {
        icurrent = iupperBound - ioffset >> 1;
        ilowerBound = icurrent + ioffset;
        icompare = BSstricmp(apExtension, ArchiveTypeExtensionsMap[ilowerBound].Extension);
        if (icompare > 0) {
            ioffset = ilowerBound;
        } else if (icompare < 0)
            iupperBound = ilowerBound;
        else
            break;
    } while (icurrent);
    if (!icompare)
        return ArchiveTypeExtensionsMap[ilowerBound].eArchiveType;
    return ARCHIVE_TYPE_MISC;
}

bool ArchiveManager::WildCardMatch(const char *apSearchName, BSHash *apHash) {
    BSHash hash(apSearchName, BSHash::HASH_FILENAME);
    return !apHash->WildCardCompare(hash);
}

Archive::~Archive() {
    DeleteDirectoryStringArray();
    DeleteFilenameStringArray(false);
    DeleteFileData();
}

void Archive::DeleteFilenameStringArray(bool abPreserveOffsets) {
    if (!(cArchiveFlags & 4)) {
        if (pFileNameStringArray)
            delete[] pFileNameStringArray;
        pFileNameStringArray = 0;
        if (pFileNameStringOffsets && !abPreserveOffsets) {
            for (unsigned int i = 0; i < uiDirectories; ++i)
                delete[] pFileNameStringOffsets[i];
            delete[] pFileNameStringOffsets;
            pFileNameStringOffsets = 0;
        }
    }
    cArchiveFlags &= ~0x20;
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

unsigned __int64 ArchiveFile::DoWrite(const void *, unsigned __int64) {
    return 0;
}

bool ArchiveFile::Exist() {
    return spArchive != 0;
}

unsigned __int64 ArchiveFile::RdNoSwap(NiBinaryStream *apThis, void *apBuffer, unsigned __int64 auiBytes, unsigned int *, unsigned int) {
    return apThis->Read(apBuffer, auiBytes);
}

void CompressedArchiveFile::Seek(__int64 aiOffset) {
    Seek(aiOffset, 1);
}

void CompressedArchiveFile::Seek(__int64 aiOffset, int aiSeekFlags) {
    Read(0, aiOffset);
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

unsigned __int64 CompressedArchiveFile::ReadString(BSStringT<wchar_t, -1, DynamicMemoryManagementPol> &, unsigned __int64) {
    return 0;
}

unsigned __int64 CompressedArchiveFile::ReadString(BSStringT<char, -1, DynamicMemoryManagementPol> &, unsigned __int64) {
    return 0;
}

unsigned __int64 CompressedArchiveFile::DoWrite(const void *, unsigned __int64) {
    return 0;
}

bool CompressedArchiveFile::Exist() {
    return spArchive != 0;
}

unsigned __int64 CompressedArchiveFile::RdNoSwap(NiBinaryStream *apThis, void *apBuffer, unsigned __int64 auiBytes, unsigned int *,
    unsigned int) {
    return apThis->Read(apBuffer, auiBytes);
}
