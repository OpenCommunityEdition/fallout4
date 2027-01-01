#pragma once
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
    const BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount> & QCache() const;
private:
    BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount> spCache;  // 0x0
};

struct FORM {
    unsigned int form;  // 0x0
    unsigned int length;  // 0x4
    unsigned int flags;  // 0x8
    unsigned int iFormID;  // 0xc
    unsigned int iVersionControl;  // 0x10
    unsigned short sFormVersion;  // 0x14
    unsigned short sVCVersion;  // 0x16
};

struct CHUNK {
    unsigned int chunk;  // 0x0
    unsigned short length;  // 0x4
};

struct FILE_HEADER {
    float fVersion;  // 0x0
    unsigned int iFormCount;  // 0x4
    unsigned int iNextFormID;  // 0x8
};

struct FORM_GROUP {
    FORM GroupData;  // 0x0
    unsigned __int64 iGroupOffset;  // 0x18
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
        unsigned int uiCellID;  // 0x0
        unsigned int uiTempOffset;  // 0x4
        unsigned int uiInteriorOffset;  // 0x8
    };
    typedef BSTHashMap<unsigned int, TESFile *, BSTDefaultScatterTable> ThreadFileMap;
    typedef BSSystemFile::Info FileDataType;
    TESFile(const char * ppath, const char * pfilename, unsigned int auiBufferSize, NiFile::OpenMode accessmode, TESFile * apParentFile);
    ~TESFile();
    bool CreateTES(const char * ppath, const char * pfilename, NiFile::OpenMode accessmode);
    bool CreateTES(NiFile::OpenMode accessmode);
    bool OpenTES(const char * apPath, const char * apFilename, NiFile::OpenMode aeAccessmode, bool abLock);
    bool OpenTES(NiFile::OpenMode accessmode, bool lock);
    bool CloseTES(bool abForceClose);
    bool DeleteTES();
    bool IsOpen();
    TES_RETURN_CODE LoadTESInfo(TESFile * apParentFile);
    TESForm * BuildTESInfoForm();
    unsigned int GetFormCount() const;
    void ModFormCount(int);
    void SetFormCount(int);
    unsigned int GetTempOffsetForCell(TESObjectCELL * apCell) const;
    unsigned int GetInteriorOffsetForCell(TESObjectCELL * apCell) const;
    void SetTempOffsetForCell(TESObjectCELL * apCell, unsigned int auiOffset);
    void SetInteriorOffsetForCell(TESObjectCELL * apCell, unsigned int auiOffset);
    float GetFileVersion() const;
    void SetFileVersion(float afVal);
    bool IsFileVersionTooHigh();
    unsigned int GetFORMSize();
    char * GetPath();
    const char * GetFilename() const;
    unsigned int GetFileSize() const;
    const BSSystemFile::Info & GetFileData() const;
    void GetCreateTime(_SYSTEMTIME * ptime) const;
    void GetLastWriteTime(_FILETIME * ft) const;
    void GetLastWriteTime(_SYSTEMTIME * ft) const;
    BSStringT<char, -1, DynamicMemoryManagementPol> * GetCreator();
    BSStringT<char, -1, DynamicMemoryManagementPol> * GetSummary();
    bool MastersChecked(BSSimpleList<TESFile *> * pFileList);
    bool GenIndexTable(BSSimpleList<TESFile *> * pFileList, bool showerror);
    TESFile * GetIndexFile(unsigned int index);
    char * GetIndexName(unsigned int index);
    unsigned int GetIndexCount();
    unsigned int GetFileIndex(TESFile * pFile);
    void ClearMasters();
    void AddMaster(const char * szMaster);
    bool AddMasters(BSSimpleList<TESFile *> * apFileList);
    void RemoveMaster(unsigned int aiIndex);
    bool DependsOnMaster(const char * apMasterName);
    bool MastersChanged();
    bool CheckMastersPresent();
    BSSimpleList<char *> * GetMasterList();
    bool SetDependenciesChecked();
    unsigned char GetCompileIndex();
    void SetCompileIndex(unsigned char acIndex);
    void ClearCompileIndex();
    bool IsCompiledFile() const;
    static bool CheckValidIDForSmallFile(unsigned int auiFormID);
    unsigned short GetSmallCompileIndex() const;
    void SetSmallCompileIndex(unsigned short aVal);
    void AddToDataHandler();
    bool CurrentGroupMayContainForm(TESForm * apForm);
    void StartGroup(FORM * apNewGroupData);
    void EndGroup();
    void OpenGroup(FORM * apGroupData);
    void CloseGroup();
    bool FindForm(TESForm * apForm);
    bool NextGroup();
    void StartAndEndGroupsForForm(TESForm * apForm);
    void CloseAllOpenGroups();
    FORM_GROUP * GetCurrentGroup();
    BSSimpleList<FORM_GROUP *> * GetGroupList();
    void TESRewind(bool getform);
    void TESRewindChunk();
    bool NextForm(bool abSkipIgnored);
    bool GetNextForm();
    void GetTESFormNoRet();
    ENUM_FORM_ID GetTESForm();
    ENUM_FORM_ID QTESForm();
    unsigned int GetOffset();
    unsigned int GetOffsetChunk();
    bool SetOffset(unsigned int newoffset);
    bool SetOffsetChunk(unsigned int newoffset);
    ENUM_FORM_ID GetFormAtOffset(unsigned int offset);
    unsigned int CopyCurrentFormToBuffer(void * apBuffer, unsigned int aiBufferSize);
    CHUNK_ID GetTESChunk();
    CHUNK_ID QTESChunk();
    bool NextChunk();
    unsigned int GetChunkSize();
    bool GetChunkData(char * apData);
    bool GetChunkData(void * apData, unsigned int auiMaxSize);
    bool GetChunkString(BSFixedString & arOutString);
    void ClearCurrentChunk();
    bool SetFilename(char * newfilename);
    TES_RETURN_CODE AddTESForm(TESForm * apForm);
    TES_RETURN_CODE StartForm(TESForm * apForm);
    void LoadForm(TESForm * apForm);
    TES_RETURN_CODE AddChunk(CHUNK_ID aChunkID, void * apData, unsigned int aiSize);
    unsigned int CloseForm();
    void SetMaster(bool master);
    bool GetMaster() const;
    void SetSmallFile(bool master);
    bool GetSmallFile() const;
    void AdjustFormIDFileIndex(unsigned int & aruiFormID) const;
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
    bool QPrecalcDataOnly() const;
    bool GetHasGroups();
    void SetHasGroups(bool abVal);
    float GetPercentage();
    void CopyToBackup();
    static void DeleteFileList(BSSimpleList<TESFile *> * apFileList);
    TESFile * GetThreadSafeFile(unsigned int auiBufferSize);
    TESFile * GetThreadSafeParent();
    void CopyThreadSafeParentAuxBuffer();
    void ClearAuxBuffer();
    void SetFile(BSFile * apFile);
    BSFile * GetFile();
    TES_RETURN_CODE GetLastFileError();
    FORM * GetFormData();
    unsigned int GetID();
    unsigned short GetFormVersion();
    bool TakeOwnership();
    static bool TakeFileOwnership(char * apFilename);
    static unsigned short GetFileFormVersion();
    unsigned int GetMasterCount();
    void ClearThreadSafeFiles();
private:
    unsigned int GetFlags();
    unsigned int GetVersionInfo();
protected:
    bool IsCurrentFormCompressed();
    unsigned int GetDecompressedBufferSize();
    char * GetDecompressedBuffer();
    void FreeDecompressedBuffer();
    void DecompressCurrentForm();
    bool ReadFormHeader();
    bool ReadChunkHeader();
    BSSimpleList<_ULARGE_INTEGER *> * GetMasterDataList();
    void ClearMasterLists();
    void SetThreadSafeParent(TESFile * apFile);
    TESFile * GetThreadSafeFileForThread(unsigned int aiThreadID, unsigned int auiBufferSize);
private:
    TES_RETURN_CODE EasyWrite(void * ptr, unsigned int count);
public:
    void ChangeBufferSize(int aiNewSize);
    bool AddAuxBuffer(unsigned int aiMinIndex, unsigned int aiMaxIndex);
    void SetTempIDOwner(bool abVal);
    bool GetTempIDOwner();
    static ENUM_FORM_ID GetTypeForTransientFormID(unsigned int auiID);
    static void SetTypeForTransientFormID(unsigned int auiID, ENUM_FORM_ID aeType);
    static void SetTempIDOwnedByFile(unsigned int aiID, TESFile * apFile);
    static bool GetTempIDCanLoadFromFile(unsigned int aiID, TESFile * apFile);
    static TESFile * GetFileForTempID(unsigned int aiID);
    void RemoveFromOwnedIDMap();
protected:
    static BSTHashMap<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable> TransientFormTypeMap;
    static NiTMap<unsigned int, TESFile *> * pOwnedTempIDMap;
    static unsigned int iOwnerFileCount;
    TES_RETURN_CODE m_lastError;  // 0x0
    TESFile * pThreadSafeParent;  // 0x8
    BSTHashMap<unsigned int, TESFile *, BSTDefaultScatterTable> ThreadSafeFileMap;  // 0x10
private:
    BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount> spPageCache;  // 0x40
    BSFile * m_pLockedFile;  // 0x48
    BSFile * m_pFile;  // 0x50
    TESBitArrayFile * pFormUserDataBitArray;  // 0x58
    TESBitArrayFile * pFormVersionBitArray;  // 0x60
    TESBitArrayFile * pFormIDBitArray;  // 0x68
    char m_Filename[260];  // 0x70
    char m_Path[260];  // 0x174
    char * m_pBuffer;  // 0x278
    unsigned int m_uiBufferAllocSize;  // 0x280
    unsigned int m_firstCellOffset;  // 0x284
    unsigned int m_currCellOffset;  // 0x288
    TESObjectCELL * m_pCurrCell;  // 0x290
    unsigned int m_currRefOffset;  // 0x298
    FORM m_currentform;  // 0x29c
    CHUNK_ID m_currentchunkID;  // 0x2b4
    unsigned int m_actualChunkSize;  // 0x2b8
    unsigned int m_filesize;  // 0x2bc
    unsigned int m_fileoffset;  // 0x2c0
    unsigned int m_formoffset;  // 0x2c4
    unsigned int m_chunkoffset;  // 0x2c8
    FORM m_saveform;  // 0x2cc
    unsigned int m_saveformoffset;  // 0x2e4
    unsigned int m_savechunkoffset;  // 0x2e8
    BSSimpleList<FORM_GROUP *> m_grouplist;  // 0x2f0
    bool bHasGroups;  // 0x300
    BSSystemFile::Info m_FileInfo;  // 0x308
    FILE_HEADER fileHeaderInfo;  // 0x328
    unsigned int m_Flags;  // 0x334
    BSSimpleList<char *> listMasters;  // 0x338
    BSSimpleList<_ULARGE_INTEGER *> listMastersData;  // 0x348
    unsigned int iMasterCount;  // 0x358
    TESFile ** m_pMasterPtrs;  // 0x360
    _FILETIME DeletedFormTime;  // 0x368
    unsigned char cCompileIndex;  // 0x370
    unsigned short sSmallFileCompileIndex;  // 0x372
    BSStringT<char, -1, DynamicMemoryManagementPol> cCreatedBy;  // 0x378
    BSStringT<char, -1, DynamicMemoryManagementPol> cSummary;  // 0x388
    char * pDecompressedFormBuffer;  // 0x398
    unsigned int iDecompressedFormBufferSize;  // 0x3a0
    void * pReservedDecompressionBuffer;  // 0x3a8
    unsigned int iReservedDecompressionBufferSize;  // 0x3b0
    BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator> * pInteriorCellOffsetData;  // 0x3b8
};

class TESFileCollection {
public:
    TESFileCollection();
    ~TESFileCollection();
    bool IsInCollection(TESFile * apFile) const;
    void RemoveFile(TESFile * apFile);
    void Clear();
    unsigned int AddNormalFile(TESFile * apFile);
    TESFile * GetNormalFile(unsigned int auiIndex) const;
    unsigned int QNormalFileCount() const;
    unsigned int AddSmallFile(TESFile * apFile);
    TESFile * GetSmallFile(unsigned int auiIndex) const;
    unsigned int QSmallFileCount() const;
    TESFile * GetFileForID(unsigned int auiFormID) const;
private:
    BSTArray<TESFile *, BSTArrayHeapAllocator> FileA;  // 0x0
    BSTArray<TESFile *, BSTArrayHeapAllocator> SmallFileA;  // 0x18
};
