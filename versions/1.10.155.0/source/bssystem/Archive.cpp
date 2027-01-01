#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "bscore/bscriticalsection.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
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

void ArchiveManager::Init(bool abUseArchives, const char *apMasterFilePath, const char *apArchiveList, unsigned __int64 auiFileBufferSize) {
    bUseArchives = abUseArchives;
    if (apArchiveList) {
        unsigned __int64 ilistSize = BSstrlen(apArchiveList);
        char *buffer = new char[ilistSize + 1];
        sMasterArchiveList = buffer;
        BSstrcpy(buffer, ilistSize + 1, apArchiveList);
    } else {
        char *pcString = new char[0];
        sMasterArchiveList = pcString;
        *pcString = '\0';
    }
    if (apMasterFilePath)
        BSstrcpy(sMasterFilePath, 260, apMasterFilePath);
    else
        BSstrcpy(sMasterFilePath, 260, "");
    uiArchiveFileBufferSizeS = auiFileBufferSize;
}

void ArchiveManager::SetRuntimeCollisions(bool abCheckRuntimeCollisions) {
    bCheckRuntimeCollisions = abCheckRuntimeCollisions;
}

void ArchiveManager::SetRetainTables(int aiDirString, int aiFileString, int aiFileOffset) {
    iRetainDirectoryStringTable = aiDirString;
    iRetainFilenameStringTable = aiFileString;
    iRetainFilenameOffsetTable = aiFileOffset;
}

void ArchiveManager::SetInvalidation(bool abInvalidate, const char *apInvalidationFile) {
    bInvalidateOlderFiles = abInvalidate;
    if (apInvalidationFile) {
        unsigned __int64 ilistSize = BSstrlen(apInvalidationFile);
        sArchiveInvalidationFile = new char[ilistSize + 1];
        BSstrcpy(sArchiveInvalidationFile, ilistSize + 1, apInvalidationFile);
    }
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

Archive *ArchiveManager::GetArchive(const char *apArchiveName) {
    Archive *pResult = 0;
    if (pArchiveList) {
        BSTArrayIterator<NiPointer<Archive> > it = pArchiveList->begin();
        for (BSTArrayIterator<NiPointer<Archive> > itEnd = pArchiveList->end(); it != itEnd; ++it) {
            NiPointer<Archive> curr = *it;
            if (curr && !BSstricmp(curr->FileName(), apArchiveName)) {
                pResult = curr;
                break;
            }
        }
    }
    return pResult;
}

bool ArchiveManager::RemoveArchive(Archive *apArchive) {
    if (!pArchiveList || !apArchive)
        return false;
    unsigned int uipos = 0xFFFFFFFF;
    unsigned int uiSize = pArchiveList->QSize();
    for (unsigned int i = 0; i < uiSize && uipos == 0xFFFFFFFF; ++i) {
        if ((*pArchiveList)[i] == apArchive)
            uipos = i;
    }
    if (uipos != 0xFFFFFFFF)
        pArchiveList->Remove(uipos, 1);
    for (unsigned int j = 0; j < 9; ++j) {
        if (spMasterArchives[0][j] == apArchive)
            SetMasterArchive(0, static_cast<ARCHIVE_TYPE_INDEX>(j), 0);
        if (spMasterArchives[1][j] == apArchive)
            SetMasterArchive(0, static_cast<ARCHIVE_TYPE_INDEX>(j), 1);
    }
    if (spLastArchive == apArchive)
        spLastArchive = 0;
    return true;
}

bool ArchiveManager::CloseArchive(Archive *apArchiveName) {
    return RemoveArchive(apArchiveName);
}

bool ArchiveManager::FindFile(const char *apFileName, ARCHIVE_TYPE aeArchiveType) {
    return GetArchiveForFile(apFileName, aeArchiveType) != 0;
}

ArchiveFile *ArchiveManager::GetFileByFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry *apFileEntry,
    unsigned int aiBufferSize, const char *apFileName) {
    ArchiveFile *pfile = 0;
    Archive *pArchive = GetMasterArchive(aeArchiveTypeIndex, apFileEntry->GetSecondaryArchiveFlag());
    if (pArchive) {
        pArchive->IncRefCount();
        pfile = pArchive->GetFileByFileEntry(apFileEntry, aiBufferSize, apFileName);
        pArchive->DecRefCount();
    }
    return pfile;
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

#ifdef BETAVERSION
void ArchiveManager::ClearFileEntryTracking() {
    BSTArray<BSFileEntry *, BSTArrayHeapAllocator> *pFileEntryTrackingArray2 = pFileEntryTrackingArray;
    delete pFileEntryTrackingArray2;
    pFileEntryTrackingArray = 0;
}
#endif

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

char *Archive::GetDirectoryString(unsigned __int64 auiDirectoryIndex) {
    if (cArchiveFlags & 0x10)
        return &pDirectoryStringArray[pDirectoryStringOffsets[auiDirectoryIndex]];
    if (QDirStrings()) {
        unsigned char clength;
        Seek(36 + static_cast<unsigned __int64>(uiDirectories) * 24, ms_iSeekSet);
        for (unsigned int i = 0; i < auiDirectoryIndex; ++i) {
            Read(&clength, 1);
            Seek(static_cast<unsigned __int64>(pDirectories[i].QFileCount()) * 16 + clength, ms_iSeekCur);
        }
        Read(&clength, 1);
        if (pDirectoryStringArray) {
            delete[] pDirectoryStringArray;
            pDirectoryStringArray = 0;
        }
        pDirectoryStringArray = new char[clength];
        Read(pDirectoryStringArray, clength);
        return pDirectoryStringArray;
    }
    return 0;
}

bool Archive::FindFile(BSHash &arDirectoryHash, BSHash &arFileNameHash, unsigned __int64 &aruiDirectoryIndex,
                       unsigned __int64 &aruiFileIndex, const char *apFileName) {
    return FindDirectory(arDirectoryHash, aruiDirectoryIndex, apFileName) &&
        FindFileInDirectory(aruiDirectoryIndex, arFileNameHash, aruiFileIndex, apFileName, false);
}

void ArchiveFile::Seek(__int64 aiOffset) {
    Seek(aiOffset, 1);
}

void ArchiveFile::Seek(__int64 aiOffset, int aiSeekFlags) {
    unsigned __int64 uioldFilePos = uiTrueFilePos;
    switch (aiSeekFlags) {
    case 1:
        uiTrueFilePos = uioldFilePos + aiOffset;
        if (uiTrueFilePos > uiFileSize)
            uiTrueFilePos = uiFileSize;
        break;
    case 2:
        if (aiOffset < 0)
            aiOffset = -aiOffset;
        if (aiOffset > uiFileSize)
            aiOffset = uiFileSize;
        uiTrueFilePos = uiFileSize - aiOffset;
        break;
    default:
        if (aiOffset > uiFileSize)
            aiOffset = uiFileSize;
        uiTrueFilePos = aiOffset;
        break;
    }
    m_uiPos += uiTrueFilePos - uioldFilePos;
    if (m_uiPos > m_uiBufferReadSize)
        Flush();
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
