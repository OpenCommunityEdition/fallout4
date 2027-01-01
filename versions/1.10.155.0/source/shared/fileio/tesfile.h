#pragma once
#include "bscore/memorymanager.h"
#include "bssystem/bsbasicstreamer.h"
#include "bscore/bsassert.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscattertable.h"
#include <windows.h>
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfile.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nisystem/nifile.h"
#include "shared/formcomponents/tesformdef.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\fileio\\TESFile.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class TESBitArrayFile;
class TESFile;
class TESForm;
class TESObjectCELL;
class TESPageCache;
struct FORM;
struct FORM_GROUP;
template <class T, class U> class BSTArray;
template <class T, class U> class NiTMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class TESPageCache : public BSTSingletonExplicit<TESPageCache> {
public:
    TESPageCache(unsigned int aPageCount);
    ~TESPageCache();
    const BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount> &QCache() const;
private:
    BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount> spCache;
};

struct FORM {
    unsigned int form;
    unsigned int length;
    unsigned int flags;
    unsigned int iFormID;
    unsigned int iVersionControl;
    unsigned short sFormVersion;
    unsigned short sVCVersion;
};

struct CHUNK {
    unsigned int chunk;
    unsigned short length;
};

struct FILE_HEADER {
    float fVersion;
    unsigned int iFormCount;
    unsigned int iNextFormID;
};

struct FORM_GROUP {
    FORM GroupData;
    unsigned __int64 iGroupOffset;
};

enum FORM_GROUP_TYPE {
    FGT_TYPE,
    FGT_WORLDCHILD,
    FGT_INTCELLBLOCK,
    FGT_INTCELLSUBBLOCK,
    FGT_EXTCELLBLOCK,
    FGT_EXTCELLSUBBLOCK,
    FGT_CELLCHILD,
    FGT_TOPICCHILD,
    FGT_PERSISTENTCHILD,
    FGT_TEMPCHILD,
    FGT_QUESTCHILD,
};

enum TES_RETURN_CODE {
    TES_ERROR_NONE,
    TES_ERROR_NOT_FOUND,
    TES_ERROR_NO_FILE,
    TES_ERROR_NO_FORM,
    TES_ERROR_NO_CHUNK,
    TES_ERROR_NO_ID,
    TES_ERROR_BAD_FILE,
    TES_ERROR_BAD_ID,
    TES_ERROR_FORM_OPEN,
    TES_ERROR_FILE_OPEN,
    TES_ERROR_WRITE_FAILURE,
    TES_ERROR_INVALID_FILE,
    TES_ERROR_FILE_IN_USE,
    TES_ERROR_CREATE_FAILURE,
};

class TESFile {
public:
    struct InteriorCellOffsetDataStruct {
        unsigned int uiCellID;
        unsigned int uiTempOffset;
        unsigned int uiInteriorOffset;
    };
    typedef BSTHashMap<unsigned int, TESFile *, BSTDefaultScatterTable> ThreadFileMap;
    typedef BSSystemFile::Info FileDataType;
    TESFile(const char *ppath, const char *pfilename, unsigned int auiBufferSize, NiFile::OpenMode accessmode, TESFile *apParentFile);
    ~TESFile();
    bool CreateTES(const char *ppath, const char *pfilename, NiFile::OpenMode accessmode);
    bool CreateTES(NiFile::OpenMode accessmode);
    bool OpenTES(const char *apPath, const char *apFilename, NiFile::OpenMode aeAccessmode, bool abLock);
    bool OpenTES(NiFile::OpenMode accessmode, bool lock);
    bool CloseTES(bool abForceClose);
    bool DeleteTES();
    bool IsOpen();
    TES_RETURN_CODE LoadTESInfo(TESFile *apParentFile);
    TESForm *BuildTESInfoForm();
    unsigned int GetFormCount() const { return fileHeaderInfo.iFormCount; }
    void ModFormCount(int);
    void SetFormCount(int);
    unsigned int GetTempOffsetForCell(TESObjectCELL *apCell) const;
    unsigned int GetInteriorOffsetForCell(TESObjectCELL *apCell) const;
    void SetTempOffsetForCell(TESObjectCELL *apCell, unsigned int auiOffset);
    void SetInteriorOffsetForCell(TESObjectCELL *apCell, unsigned int auiOffset);
    float GetFileVersion() const { return fileHeaderInfo.fVersion; }
    void SetFileVersion(float afVal) { fileHeaderInfo.fVersion = afVal; }
    bool IsFileVersionTooHigh();
    unsigned int GetFORMSize() { return 24; }
    char *GetPath() { return m_Path; }
    const char *GetFilename() const { return m_Filename; }
    unsigned int GetFileSize() const { return m_filesize; }
    const BSSystemFile::Info &GetFileData() const { return m_FileInfo; }
    void GetCreateTime(_SYSTEMTIME *ptime) const;
    void GetLastWriteTime(_FILETIME *ft) const;
    void GetLastWriteTime(_SYSTEMTIME *ft) const;
    BSStringT<char, -1, DynamicMemoryManagementPol> *GetCreator();
    BSStringT<char, -1, DynamicMemoryManagementPol> *GetSummary();
    bool MastersChecked(BSSimpleList<TESFile *> *pFileList);
    bool GenIndexTable(BSSimpleList<TESFile *> *pFileList, bool showerror);
    TESFile *GetIndexFile(unsigned int index);
    char *GetIndexName(unsigned int index);
    unsigned int GetIndexCount();
    unsigned int GetFileIndex(TESFile *pFile);
    void ClearMasters();
    void AddMaster(const char *szMaster);
    bool AddMasters(BSSimpleList<TESFile *> *apFileList);
    void RemoveMaster(unsigned int aiIndex);
    bool DependsOnMaster(const char *apMasterName);
    bool MastersChanged();
    bool CheckMastersPresent();
    BSSimpleList<char *> *GetMasterList() { return &listMasters; }
    bool SetDependenciesChecked();
    unsigned char GetCompileIndex();
    void SetCompileIndex(unsigned char acIndex);
    void ClearCompileIndex();
    bool IsCompiledFile() const;
    static bool CheckValidIDForSmallFile(unsigned int auiFormID);
    unsigned short GetSmallCompileIndex() const { return sSmallFileCompileIndex; }
    void SetSmallCompileIndex(unsigned short aVal) { sSmallFileCompileIndex = aVal; }
    void AddToDataHandler();
    bool CurrentGroupMayContainForm(TESForm *apForm);
    void StartGroup(FORM *apNewGroupData);
    void EndGroup();
    void OpenGroup(FORM *apGroupData);
    void CloseGroup();
    bool FindForm(TESForm *apForm);
    bool NextGroup();
    void StartAndEndGroupsForForm(TESForm *apForm);
    void CloseAllOpenGroups();
    FORM_GROUP *GetCurrentGroup();
    BSSimpleList<FORM_GROUP *> *GetGroupList();
    void TESRewind(bool getform);
    void TESRewindChunk();
    bool NextForm(bool abSkipIgnored);
    bool GetNextForm();
    void GetTESFormNoRet();
    ENUM_FORM_ID GetTESForm();
    ENUM_FORM_ID QTESForm();
    unsigned int GetOffset() { return m_fileoffset; }
    unsigned int GetOffsetChunk();
    bool SetOffset(unsigned int newoffset);
    bool SetOffsetChunk(unsigned int newoffset);
    ENUM_FORM_ID GetFormAtOffset(unsigned int offset);
    unsigned int CopyCurrentFormToBuffer(void *apBuffer, unsigned int aiBufferSize);
    CHUNK_ID GetTESChunk();
    CHUNK_ID QTESChunk();
    bool NextChunk();
    unsigned int GetChunkSize() { return m_actualChunkSize; }
    bool GetChunkData(char *apData);
    bool GetChunkData(void *apData, unsigned int auiMaxSize);
    template <class T>
    bool GetChunkData(T &arData) { return GetChunkData(&arData, sizeof(T)); }

    // Reads a form ID into a pointer, for TESForm::InitItemT to turn it into the form.
    template <class T>
    bool GetChunkFormID(T *&arpFormPtr) {
        unsigned int uiformID = 0;
        bool bres = GetChunkData(uiformID);
        if (bres)
            arpFormPtr = reinterpret_cast<T *>(static_cast<size_t>(uiformID));
        return bres;
    }

    template <class T>
    bool GetChunkDataArray(T *apData, unsigned int auiCount) { return GetChunkData(apData, auiCount * sizeof(T)); }

    template <class T>
    bool GetChunkDataStruct(T &aStruct) { return GetChunkData(&aStruct, sizeof(T)); }

    // For a structure that reads itself, by the version of the form.
    template <class T>
    bool GetChunkDataStructStream(T &aStruct) {
        BSStreamer::ScrapStreamer buffer(GetChunkSize(), false);
        buffer.SetVersion(GetFormVersion());
        bool bres = GetChunkData(const_cast<unsigned char *>(buffer.QBuffer()), buffer.QMaxSize());
        if (bres)
            aStruct.LoadFrom(buffer);
        return bres;
    }

    template <class T>
    bool GetChunkDataStructArray(T *apData, unsigned int auiCount) { return GetChunkData(apData, auiCount * sizeof(T)); }

    template <class T>
    bool GetChunkDataStructArrayStream(T *apData, unsigned int auiCount) {
        BSStreamer::ScrapStreamer streamer(GetChunkSize(), false);
        streamer.SetVersion(GetFormVersion());
        bool bres = GetChunkData(const_cast<unsigned char *>(streamer.QBuffer()), GetChunkSize());
        if (bres) {
            for (unsigned int i = 0; i < auiCount; ++i)
                apData[i].LoadFrom(streamer);
        }
        return bres;
    }

    // The keys are in this chunk, the values in the next.
    template <class Key, class Value>
    bool GetChunkDataMap(CHUNK_ID aeValueChunkID, BSTHashMap<Key, Value> &arMap) {
        unsigned int uicount = GetChunkSize() / sizeof(Key);
        MemoryManager::AutoScrapBuffer kkeysBuf(uicount * sizeof(Key), 8);
        MemoryManager::AutoScrapBuffer kvaluesBuf(uicount * sizeof(Value), 8);
        Key *pkeysBuf = static_cast<Key *>(kkeysBuf.QPtr());
        Value *pvaluesBuf = static_cast<Value *>(kvaluesBuf.QPtr());
        arMap.Clear(false);
        bool bres = GetChunkDataArray(pkeysBuf, uicount);
        if (bres) {
            NextChunk();
#ifdef BETAVERSION
            BSASSERT(705, GetTESChunk() == aeValueChunkID, "Next chunk when reading map has incorrect ID.");
            bres = GetChunkDataArray(pvaluesBuf, uicount);
#else
            bres = GetTESChunk() == aeValueChunkID && GetChunkDataArray(pvaluesBuf, uicount);
#endif
            if (bres) {
                for (unsigned int i = 0; i < uicount; ++i)
                    arMap.SetAt(pkeysBuf[i], pvaluesBuf[i]);
            }
        }
        return bres;
    }
    bool GetChunkString(BSFixedString &arOutString);
    void ClearCurrentChunk() {
        m_currentchunkID = NO_CHUNK;
        m_actualChunkSize = 0;
    }
    bool SetFilename(char *newfilename);
    TES_RETURN_CODE AddTESForm(TESForm *apForm);
    TES_RETURN_CODE StartForm(TESForm *apForm);
    void LoadForm(TESForm *apForm);
    TES_RETURN_CODE AddChunk(CHUNK_ID aChunkID, void *apData, unsigned int aiSize);
    unsigned int CloseForm();
    void SetMaster(bool master);
    bool GetMaster() const;
    void SetSmallFile(bool master);
    bool GetSmallFile() const;
    void AdjustFormIDFileIndex(unsigned int &aruiFormID) const;
    void SetOptimizedFile(bool abVal);
    bool GetOptimizedFile() const;
    void SetChecked(bool checked);
    bool GetChecked() const;
    void SetAltered(bool altered);
    bool GetAltered() const;
    void SetActive(bool active);
    bool GetActive() const;
    void SetDelocalized(bool abDelocalized);
    bool QDelocalized() const;
    void SetPrecalcDataOnly(bool);
    bool QPrecalcDataOnly() const { return (m_Flags >> 8) & 1; }
    bool GetHasGroups() { return bHasGroups; }
    void SetHasGroups(bool abVal) { bHasGroups = abVal; }
    float GetPercentage();
    void CopyToBackup();
    static void DeleteFileList(BSSimpleList<TESFile *> *apFileList);
    TESFile *GetThreadSafeFile(unsigned int auiBufferSize);
    TESFile *GetThreadSafeParent();
    void CopyThreadSafeParentAuxBuffer();
    void ClearAuxBuffer();
    void SetFile(BSFile *apFile);
    BSFile *GetFile() { return m_pFile; }
    TES_RETURN_CODE GetLastFileError();
    FORM *GetFormData() { return &m_currentform; }
    unsigned int GetID() { return m_currentform.iFormID; }
    unsigned short GetFormVersion() { return m_currentform.sFormVersion; }
    bool TakeOwnership();
    static bool TakeFileOwnership(char *apFilename);
    static unsigned short GetFileFormVersion();
    unsigned int GetMasterCount() { return iMasterCount; }
    void ClearThreadSafeFiles();
private:
    unsigned int GetFlags() { return m_currentform.flags; }
    unsigned int GetVersionInfo();
protected:
    bool IsCurrentFormCompressed() { return m_currentform.form != formEnumString[2].iFormString && (m_currentform.flags & 0x40000) != 0; }
    unsigned int GetDecompressedBufferSize() { return iDecompressedFormBufferSize; }
    char *GetDecompressedBuffer();
    void FreeDecompressedBuffer();
    void DecompressCurrentForm();
    bool ReadFormHeader();
    bool ReadChunkHeader();
    BSSimpleList<_ULARGE_INTEGER *> *GetMasterDataList() { return &listMastersData; }
    void ClearMasterLists();
    void SetThreadSafeParent(TESFile *apFile);
    TESFile *GetThreadSafeFileForThread(unsigned int aiThreadID, unsigned int auiBufferSize);
private:
    TES_RETURN_CODE EasyWrite(void *ptr, unsigned int count);
public:
    void ChangeBufferSize(int aiNewSize);
    bool AddAuxBuffer(unsigned int aiMinIndex, unsigned int aiMaxIndex);
    void SetTempIDOwner(bool abVal);
    bool GetTempIDOwner();
    static ENUM_FORM_ID GetTypeForTransientFormID(unsigned int auiID);
    static void SetTypeForTransientFormID(unsigned int auiID, ENUM_FORM_ID aeType);
    static void SetTempIDOwnedByFile(unsigned int aiID, TESFile *apFile);
    static bool GetTempIDCanLoadFromFile(unsigned int aiID, TESFile *apFile);
    static TESFile *GetFileForTempID(unsigned int aiID);
    void RemoveFromOwnedIDMap();
protected:
    static BSTHashMap<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable> TransientFormTypeMap;
    static NiTMap<unsigned int, TESFile *> *pOwnedTempIDMap;
    static unsigned int iOwnerFileCount;
    TES_RETURN_CODE m_lastError;
    TESFile *pThreadSafeParent;
    BSTHashMap<unsigned int, TESFile *, BSTDefaultScatterTable> ThreadSafeFileMap;
private:
    BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount> spPageCache;
    BSFile *m_pLockedFile;
    BSFile *m_pFile;
    TESBitArrayFile *pFormUserDataBitArray;
    TESBitArrayFile *pFormVersionBitArray;
    TESBitArrayFile *pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char *m_pBuffer;
    unsigned int m_uiBufferAllocSize;
    unsigned int m_firstCellOffset;
    unsigned int m_currCellOffset;
    TESObjectCELL *m_pCurrCell;
    unsigned int m_currRefOffset;
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    unsigned int m_actualChunkSize;
    unsigned int m_filesize;
    unsigned int m_fileoffset;
    unsigned int m_formoffset;
    unsigned int m_chunkoffset;
    FORM m_saveform;
    unsigned int m_saveformoffset;
    unsigned int m_savechunkoffset;
    BSSimpleList<FORM_GROUP *> m_grouplist;
    bool bHasGroups;
    BSSystemFile::Info m_FileInfo;
    FILE_HEADER fileHeaderInfo;
    unsigned int m_Flags;
    BSSimpleList<char *> listMasters;
    BSSimpleList<_ULARGE_INTEGER *> listMastersData;
    unsigned int iMasterCount;
    TESFile **m_pMasterPtrs;
    _FILETIME DeletedFormTime;
    unsigned char cCompileIndex;
    unsigned short sSmallFileCompileIndex;
    BSStringT<char, -1, DynamicMemoryManagementPol> cCreatedBy;
    BSStringT<char, -1, DynamicMemoryManagementPol> cSummary;
    char *pDecompressedFormBuffer;
    unsigned int iDecompressedFormBufferSize;
    void *pReservedDecompressionBuffer;
    unsigned int iReservedDecompressionBufferSize;
    BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator> *pInteriorCellOffsetData;
};

class TESFileCollection {
public:
    TESFileCollection() {}
    ~TESFileCollection() {}
    bool IsInCollection(TESFile *apFile) const { return IsInArray(FileA, apFile) || IsInArray(SmallFileA, apFile); }
    void RemoveFile(TESFile *apFile) {
        if (!RemoveFirstEqual(FileA, apFile))
            RemoveFirstEqual(SmallFileA, apFile);
    }
    void Clear() {
        FileA.Clear(true);
        SmallFileA.Clear(true);
    }
    unsigned int AddNormalFile(TESFile *apFile) { return FileA.Add(apFile); }
    TESFile *GetNormalFile(unsigned int auiIndex) const { return auiIndex < FileA.QSize() ? FileA[auiIndex] : 0; }
    unsigned int QNormalFileCount() const { return FileA.QSize(); }
    unsigned int AddSmallFile(TESFile *apFile) { return SmallFileA.Add(apFile); }
    TESFile *GetSmallFile(unsigned int auiIndex) const { return auiIndex < SmallFileA.QSize() ? SmallFileA[auiIndex] : 0; }
    unsigned int QSmallFileCount() const { return SmallFileA.QSize(); }
    TESFile *GetFileForID(unsigned int auiFormID) const {
        unsigned int uifile = auiFormID >> 24;
        if (uifile == 0xFE) {
            unsigned int uismall = (auiFormID >> 12) & 0xFFF;
            if (uismall < SmallFileA.QSize())
                return SmallFileA[uismall];
        } else if (uifile < FileA.QSize())
            return FileA[uifile];
        return 0;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachNormalFile(const Functor &arFunc) const { return FileA.ForEach(arFunc); }
    template <class Functor>
    BSContainer::ForEachResult ForEachSmallFile(const Functor &arFunc) const { return SmallFileA.ForEach(arFunc); }
    template <class Functor>
    BSContainer::ForEachResult ForEachFile(const Functor &arFunc) const {
        BSContainer::ForEachResult eres = ForEachNormalFile(arFunc);
        if (eres == BSContainer::Continue)
            eres = ForEachSmallFile(arFunc);
        return eres;
    }

private:
    BSTArray<TESFile *, BSTArrayHeapAllocator> FileA;
    BSTArray<TESFile *, BSTArrayHeapAllocator> SmallFileA;
};
