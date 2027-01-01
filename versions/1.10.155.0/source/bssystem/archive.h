#pragma once
#include <windows.h>
#include "bscore/bscriticalsection.h"
#include "bssystem/bsarchive.h"
#include "bssystem/bsfile.h"
#include "bssystem/bssystemenums.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Archive;
class ArchiveFile;
class BSDirectoryEntry;
class BSFileEntry;
class BSHash;
class BSTArrayHeapAllocator;
class NiBinaryStream;
struct ArchiveTypeExtension;
template <class T, class U> class BSTArray;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSSimpleList;

struct ArchiveTypeExtension {
    char Extension[4];
    ARCHIVE_TYPE eArchiveType;
};

class ArchiveManager {
public:
    static void Init(bool abUseArchives, const char *apMasterFilePath, const char *apArchiveList, unsigned __int64 auiFileBufferSize);
    static void SetRuntimeCollisions(bool abCheckRuntimeCollisions);
    static void SetRetainTables(int aiDirString, int aiFileString, int aiFileOffset);
    static void SetInvalidation(bool abInvalidate, const char *apInvalidationFile);
    static void Shutdown();
    static bool ArchivesEnabled() { return bUseArchives; }
    static bool OpenMasterArchives();
    static Archive *OpenArchive(const char *apArchiveName, unsigned short aiForceArchiveType, bool abInvalidateOtherArchives);
    static Archive *GetArchive(const char *apArchiveName);
    static void AddArchive(Archive *apArchive);
    static bool RemoveArchive(Archive *apArchive);
    static bool CloseArchive(Archive *apArchiveName);
    static bool CloseArchive(const char *apArchiveName);
    static void CloseAll();
    static ArchiveFile *GetFile(const char *apFileName, unsigned int aiBufferSize, ARCHIVE_TYPE aeArchiveType);
    static Archive *GetArchiveForFile(const char *apFileName, ARCHIVE_TYPE aeArchiveType);
    static bool FindFile(const char *apFileName, ARCHIVE_TYPE aeArchiveType);
    static ArchiveFile *GetFileByFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry *apFileEntry, unsigned int aiBufferSize, const char *apFileName);
    static BSFileEntry *GetFileEntryForFile(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSHash &arDirectoryHash, BSHash &arFileNameHash, const char *apFileName);
    static bool GetFileNameForFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry *apFileEntry, char *apFileName);
    static Archive *GetArchiveForFileEntry(BSFileEntry *apFileEntry);
    static void AddToFileList(BSSimpleList<const char *> *apFileNameList, const char *apSearchName, const char *apBaseFilename, ARCHIVE_TYPE aeArchiveType);
    static BSHash **AddArchiveToFileList(Archive *apArchive, unsigned int aiNumFiles, BSHash **apHashArray, BSHash &arDirectoryHash, BSHash &arSearchHash, BSSimpleList<const char *> *apFileNameList, const char *apBaseFilename);
    static bool GetRandomFileNameForDirectory(const char *apDirectory, char *apFileName, ARCHIVE_TYPE aeArchiveType);
    static bool GetFileNameForSmallestFileInDirectory(const char *apDirectory, char *apFileName, ARCHIVE_TYPE aeArchiveType);
    static void InvalidateFileInArchives(BSHash &arDirectoryHash, BSHash &arFileHash, unsigned int aiArchiveTypes);
    static void LoadInvalidationFile(const char *apFileName);
    static bool InvalidateFile(const char *apFileName);
    static BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator> *GetArchiveList();
    static bool WildCardMatch(const char *apSearchName, BSHash *apHash);
    static ARCHIVE_TYPE GetArchiveTypeFromFileName(const char *apFileName);
    static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(const char *apExtension);
    static const char *TrimFileName(const char *apFileName);
    static bool OutputProfileStats(char *apFileName);
    static void CleanupArchiveStringsAfterStartup();
    static Archive *GetMasterArchive(ARCHIVE_TYPE_INDEX aeTypeIndex, unsigned int aiIndex) { return spMasterArchives[aiIndex][aeTypeIndex]; }
    static Archive *GetMasterArchive(ARCHIVE_TYPE_INDEX aeTypeIndex) {
        return spMasterArchives[0][aeTypeIndex] ? spMasterArchives[0][aeTypeIndex] : spMasterArchives[1][aeTypeIndex];
    }
    static void SetMasterArchive(Archive *apArchive, ARCHIVE_TYPE_INDEX aeTypeIndex, unsigned int aiIndex);
    static unsigned __int64 QArchiveFileBufferSize() { return uiArchiveFileBufferSizeS; }
    static void SetStartupFinished();
    static void SetInvalidateOlderFiles(bool);
    static bool QInvalidateOlderFiles() { return bInvalidateOlderFiles; }
    static void SetCheckRuntimeCollisions(bool);
    static bool QCheckRuntimeCollisions() { return bCheckRuntimeCollisions; }
    static void SetRetainDirectoryStringTable(int);
    static int QRetainDirectoryStringTable() { return iRetainDirectoryStringTable; }
    static void SetRetainFilenameStringTable(int);
    static int QRetainFilenameStringTable() { return iRetainFilenameStringTable; }
    static void SetRetainFilenameOffsetTable(int);
    static int QRetainFilenameOffsetTable() { return iRetainFilenameOffsetTable; }
    static void SetInvalidateFileNameHashes(BSTArray<BSHash *, BSTArrayHeapAllocator> *);
    static BSTArray<BSHash *, BSTArrayHeapAllocator> *QInvalidateFileNameHashes() { return pInvalidateFileNameHashes; }
    static void SetInvalidateDirectoryHashes(BSTArray<BSHash *, BSTArrayHeapAllocator> *);
    static BSTArray<BSHash *, BSTArrayHeapAllocator> *QInvalidateDirectoryHashes() { return pInvalidateDirectoryHashes; }
    static char *QMasterFilePath() { return sMasterFilePath; }
protected:
    static bool bInvalidateOlderFiles;
    static bool bCheckRuntimeCollisions;
    static int iRetainDirectoryStringTable;
    static int iRetainFilenameStringTable;
    static int iRetainFilenameOffsetTable;
    static BSTArray<BSHash *, BSTArrayHeapAllocator> *pInvalidateFileNameHashes;
    static BSTArray<BSHash *, BSTArrayHeapAllocator> *pInvalidateDirectoryHashes;
    static char sMasterFilePath[260];
    static BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator> *pArchiveList;
    static NiPointer<Archive> spLastArchive;
    static ArchiveTypeExtension ArchiveTypeExtensionsMap[0];
    static NiPointer<Archive> spMasterArchives[2][9];
    static bool bUseArchives;
    static char *sArchiveInvalidationFile;
    static char *sMasterArchiveList;
    static unsigned __int64 uiArchiveFileBufferSizeS;
#ifdef BETAVERSION
    static bool bTrackFileEntryLoading;
    static BSTArray<BSFileEntry *, BSTArrayHeapAllocator> *pFileEntryTrackingArray;
#endif
#ifdef BETAVERSION
public:
    static bool GetTrackFileEntryLoading();
    static void SetTrackFileEntryLoading(bool);
    static void TrackFileEntryLoad(BSFileEntry *apFileEntry);
    static void ClearFileEntryTracking();
    static void OutputFileEntryTracking(char *apCellName, unsigned int aiCellID);
#endif
};

class Archive : public BSArchive, public BSFile, public NiRefObject {
public:
    enum ARCHIVE_FLAGS {
        ARCHIVE_FLAG_DISABLED = 1,
        ARCHIVE_FLAG_PRIMARY = 4,
        ARCHIVE_FLAG_SECONDARY = 8,
        ARCHIVE_FLAG_HAS_DIRECTORY_STRINGS = 16,
        ARCHIVE_FLAG_HAS_FILE_STRINGS = 32,
    };
    Archive(char *apArchiveName, unsigned __int64 auiBufferSize, bool abSecondaryArchive, bool abInvalidateOtherArchives);
    virtual ~Archive();
    void SetDisabled(bool abValue) {
        if (abValue)
            cArchiveFlags |= ARCHIVE_FLAG_DISABLED;
        else
            cArchiveFlags &= ~ARCHIVE_FLAG_DISABLED;
    }
    bool GetDisabled() { return (cArchiveFlags & ARCHIVE_FLAG_DISABLED) ? true : false; }
    void SetPrimary(bool);
    bool GetPrimary() { return (cArchiveFlags & ARCHIVE_FLAG_PRIMARY) ? true : false; }
    void SetSecondary(bool abValue) {
        if (abValue)
            cArchiveFlags |= ARCHIVE_FLAG_SECONDARY;
        else
            cArchiveFlags &= ~ARCHIVE_FLAG_SECONDARY;
    }
    bool GetSecondary() { return (cArchiveFlags & ARCHIVE_FLAG_SECONDARY) ? true : false; }
    void SetHasDirectoryStrings(bool abValue) {
        if (abValue)
            cArchiveFlags |= ARCHIVE_FLAG_HAS_DIRECTORY_STRINGS;
        else
            cArchiveFlags &= ~ARCHIVE_FLAG_HAS_DIRECTORY_STRINGS;
    }
    bool GetHasDirectoryStrings() { return (cArchiveFlags & ARCHIVE_FLAG_HAS_DIRECTORY_STRINGS) ? true : false; }
    void SetHasFileStrings(bool abValue) {
        if (abValue)
            cArchiveFlags |= ARCHIVE_FLAG_HAS_FILE_STRINGS;
        else
            cArchiveFlags &= ~ARCHIVE_FLAG_HAS_FILE_STRINGS;
    }
    bool GetHasFileStrings() { return (cArchiveFlags & ARCHIVE_FLAG_HAS_FILE_STRINGS) ? true : false; }
    const char *DoesFileCollide(BSHash &arDirectoryHash, BSHash &arFileNameHash, char *apFileName);
    unsigned __int64 FindNewerAndInvalidate();
    bool FindFile(BSHash &arDirectoryHash, BSHash &arFileNameHash, unsigned __int64 &aruiDirectoryIndex, unsigned __int64 &aruiFileIndex, const char *apFileName);
    bool FindDirectory(BSHash &arDirectoryHash, unsigned __int64 &aruiDirectoryIndex, const char *apFileName);
    bool FindFileInDirectory(unsigned __int64 auiDirectoryIndex, BSHash &arFileNameHash, unsigned __int64 &aruiFileIndex, const char *apFileName, bool abSkipSecondaryArchiveCheck);
    ArchiveFile *GetFile(unsigned __int64 auiDirectoryIndex, unsigned __int64 auiFileIndex, unsigned __int64 auiBufferSize, const char *apFileName);
    ArchiveFile *GetFileByFileEntry(BSFileEntry *apFileEntry, unsigned __int64 auiBufferSize, const char *apFileName);
    BSFileEntry *GetFileEntryForFile(BSHash &arDirectoryHash, BSHash &arFileNameHash, const char *apFileName);
    BSDirectoryEntry *GetDirectory(unsigned __int64 auiDirectoryIndex) { return &pDirectories[auiDirectoryIndex]; }
    bool InvalidateFile(BSHash &, BSHash &, const char *);
    bool InvalidateFile(unsigned __int64, BSHash &, const char *);
    bool QRetainDirectoryStringTable() {
        return CheckRetain(QRetainDirectoryNames(), ArchiveManager::QRetainDirectoryStringTable());
    }
    bool QRetainFilenameStringTable() { return CheckRetain(QRetainFileNames(), ArchiveManager::QRetainFilenameStringTable()); }
    bool QRetainFilenameOffsetTable() {
        return CheckRetain(QRetainFileNameOffsets(), ArchiveManager::QRetainFilenameOffsetTable());
    }
    bool QLoadStrings() {
        return ArchiveManager::QInvalidateOlderFiles() || ArchiveManager::QCheckRuntimeCollisions() || QRetainStringsDuringStartup() ||
               QRetainDirectoryStringTable() || QRetainFilenameStringTable() || QRetainFilenameOffsetTable();
    }
    // The setting in the ini file is 0 for never, 1 for what the archive says, and anything else for always.
    bool CheckRetain(bool abArchive, int aiINI) {
        if (aiINI == 1)
            return abArchive;
        return aiINI != 0;
    }
    char *GetDirectoryString(unsigned __int64 auiDirectoryIndex);
    char *GetFileString(unsigned __int64 aiDirectoryIndex, unsigned __int64 aiFileIndex);
    char *GetFileNameForFileEntry(BSFileEntry *apFileEntry);
    unsigned __int64 GetDirectoryIndexForFileEntry(BSFileEntry *apFileEntry);
    unsigned __int64 GetFileIndexForFileEntryFromDirectory(unsigned __int64 auiDirectoryIndex, BSFileEntry *apFileEntry);
    const char *GetFileName() const;
    void CriticalSectionEnter(const char *apName) { ArchiveCriticalSection.Enter(apName); }
    void CriticalSectionLeave() { ArchiveCriticalSection.Leave(); }
    __int64 &GetArchiveFileTime();
    void SetArchiveFileTime(const __int64 &arFileTime) { ArchiveFileTime = arFileTime; }
    bool CheckInvalidateFile(BSFileEntry *apFile, const char *apFileName);
    bool CheckValidFile(BSFileEntry *apFileEntry, bool abSkipSecondaryArchiveCheck);
protected:
    unsigned int InvalidateOlderFilesByPath(const char *apBasePath, const char *apPath, _FILETIME *apArchiveTime);
    void DeleteDirectoryStringArray();
    void DeleteFilenameStringArray(bool abPreserveOffsets);
    void DeleteFileData();
    bool PlatformGetLastWriteTime(_FILETIME *);
    __int64 ArchiveFileTime;
    unsigned __int64 uiFileNameArrayOffset;
    unsigned __int64 uiLastDirectoryIndex;
    unsigned __int64 uiLastFileIndex;
    BSCriticalSection ArchiveCriticalSection;
    unsigned char cArchiveFlags;
    char *pDirectoryStringArray;
    unsigned __int64 *pDirectoryStringOffsets;
    char *pFileNameStringArray;
    unsigned __int64 **pFileNameStringOffsets;
};

class ArchiveFile : public BSFile {
public:
    virtual ~ArchiveFile();
    virtual bool Open(bool, bool);
    virtual void Seek(__int64 aiOffset, int aiSeekFlags);
    virtual void Seek(__int64 aiOffset);
    virtual unsigned __int64 GetSize();
    virtual bool Exist();
    static unsigned __int64 RdNoSwap(NiBinaryStream *, void *, unsigned __int64, unsigned int *, unsigned int);
protected:
    ArchiveFile(const char *apFileName, Archive *apArchive, __int64 aiOffset, unsigned __int64 auiSize, unsigned __int64 auiBufferSize);
    unsigned __int64 ReadFromArchive(void *apReadBuffer, unsigned __int64 auiByteCount, __int64 aiOffset);
    unsigned __int64 ReadFromBuffer(void *apReadBuffer, unsigned __int64 auiByteCount);
    virtual unsigned __int64 ReadString(BSStringT<char, -1, DynamicMemoryManagementPol> &arString, unsigned __int64 auiMaxLength);
    virtual unsigned __int64 ReadString(BSStringT<wchar_t, -1, DynamicMemoryManagementPol> &arString, unsigned __int64 auiMaxLength);
    void CriticalSectionEnter(const char *pName) {
        if (spArchive)
            spArchive->CriticalSectionEnter(pName);
    }
    void CriticalSectionLeave() {
        if (spArchive)
            spArchive->CriticalSectionLeave();
    }
private:
    virtual unsigned __int64 DoRead(void *apReadBuffer, unsigned __int64 auiByteCount);
    virtual unsigned __int64 DoWrite(const void *, unsigned __int64);
protected:
    NiPointer<Archive> spArchive;
    __int64 iArchiveOffset;
};

class CompressedArchiveFile : public ArchiveFile {
public:
    virtual ~CompressedArchiveFile();
    virtual bool Open(bool abWaitForOpen, bool abTextMode);
    virtual void Seek(__int64 aiOffset, int aiSeekFlags);
    virtual void Seek(__int64 aiOffset);
    virtual unsigned __int64 GetSize();
    virtual unsigned __int64 GetFileSize() const;
    virtual bool Exist();
    static unsigned __int64 RdNoSwap(NiBinaryStream *, void *, unsigned __int64, unsigned int *, unsigned int);
protected:
    CompressedArchiveFile(const char *apFileName, Archive *apArchive, __int64 aiOffset, unsigned __int64 auiSize, unsigned __int64 auiBufferSize);
    unsigned __int64 StandardReadF(void *apReadBuffer, unsigned __int64 auiByteCount);
    virtual unsigned __int64 ReadString(BSStringT<char, -1, DynamicMemoryManagementPol> &, unsigned __int64);
    virtual unsigned __int64 ReadString(BSStringT<wchar_t, -1, DynamicMemoryManagementPol> &, unsigned __int64);
private:
    virtual unsigned __int64 DoRead(void *apReadBuffer, unsigned __int64 auiByteCount);
    virtual unsigned __int64 DoWrite(const void *, unsigned __int64);
protected:
    void *pZStream;
    char *pUncompressedBuffer;
    unsigned __int64 uiUncompressedFileSize;
    unsigned __int64 uiUncompressedBufferSize;
    unsigned __int64 uiUncompressedBufferPos;
    unsigned __int64 uiUncompressedBufferReadSize;
};

inline void ArchiveManager::SetMasterArchive(Archive *apArchive, ARCHIVE_TYPE_INDEX aeTypeIndex, unsigned int aiIndex) {
    spMasterArchives[aiIndex][aeTypeIndex] = apArchive;
}
