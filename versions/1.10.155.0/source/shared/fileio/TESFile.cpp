#include <string.h>
#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.inl"
#include "bscore/scrapheap.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfile.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "gamebryo/corelibs/nisystem/nifile.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/world/tesobjectcell.h"

extern FORM_ENUM_STRING formEnumString[159];

SettingT<INISettingCollection> fMasterFilePreLoadMB("fMasterFilePreLoadMB:General", 40.0f);
SettingT<INISettingCollection> bEnableFileStreamerForESM("bEnableFileStreamerForESM:General", true);
SettingT<INISettingCollection> iESMFileStreamerPriority("iESMFileStreamerPriority:General", 1);

unsigned short TESFile::GetFileFormVersion() {
    return 131;
}

bool TESFile::CreateTES(NiFile::OpenMode accessmode) {
    return CreateTES(m_Path, m_Filename, accessmode);
}

bool TESFile::IsOpen() {
    return m_pFile != 0;
}

bool TESFile::OpenTES(NiFile::OpenMode accessmode, bool lock) {
    return OpenTES(m_Path, m_Filename, accessmode, lock);
}

void TESFile::GetCreateTime(_SYSTEMTIME *ptime) const {
    _FILETIME local;
    FileTimeToLocalFileTime(&m_FileInfo.CreateTime, &local);
    FileTimeToSystemTime(&local, ptime);
}

void TESFile::GetLastWriteTime(_SYSTEMTIME *ptime) const {
    _FILETIME local;
    FileTimeToLocalFileTime(&m_FileInfo.ModifyTime, &local);
    FileTimeToSystemTime(&local, ptime);
}

bool TESFile::SetDependenciesChecked() {
    bool bok = true;
    LoadTESInfo(0);
    GenIndexTable(TESDataHandler::QInstance().GetFileList(), bok);
    float fVersion = 1.0f;
    if (fileHeaderInfo.fVersion <= fVersion) {
        unsigned int uicount = 0;
        unsigned int uiindex = iMasterCount;
        while (uicount < uiindex && bok) {
            ++uicount;
            TESFile *psearch = GetIndexFile(uicount);
            bok = false;
            if (psearch && psearch->fileHeaderInfo.fVersion <= fVersion) {
                if (!psearch->GetChecked()) {
                    psearch->m_Flags |= 4;
                    bok = psearch->SetDependenciesChecked();
                } else {
                    bok = true;
                    continue;
                }
            }
            if (!bok) {
                BSSimpleList<char *> *pList = GetMasterList();
                if (pList->GetItem()) {
                    for (unsigned int count = 1; count < uicount; ++count) {
                        pList = pList->GetNext();
                        if (!pList)
                            break;
                    }
                }
            }
        }
    } else {
        m_Flags &= ~0xC;
    }
    return bok;
}

TESFile *TESFile::GetIndexFile(unsigned int index) {
    if (index > iMasterCount)
        return 0;
    if (!index)
        return this;
    TESFile **children = m_pMasterPtrs;
    if (!children)
        return 0;
    return children[index - 1];
}

char *TESFile::GetIndexName(unsigned int index) {
    BSSimpleList<char *> *pList = GetMasterList();
    if (!pList->GetItem())
        return 0;
    for (unsigned int count = 1; count < index; ++count) {
        pList = pList->GetNext();
        if (!pList)
            return 0;
    }
    return pList->GetItem();
}

unsigned int TESFile::GetIndexCount() {
    return iMasterCount;
}

unsigned int TESFile::GetFileIndex(TESFile *pFile) {
    TESFile **arr = m_pMasterPtrs;
    unsigned int index = GetMasterCount();
    unsigned int count = 0;
    if (!arr)
        return count;
    for (; count < index; ++count) {
        if (arr[count] == pFile)
            return count + 1;
    }
    return 0;
}

void TESFile::ClearMasters() {
    ClearMasterLists();
}

bool TESFile::AddMasters(BSSimpleList<TESFile *> *apFileList) {
    AutoMemContext tempMemContext(MC_GAME_MASTERFILE, false, __FILE__, __LINE__);
    bool bchanged = false;
    for (BSSimpleList<TESFile *> *plist = apFileList; plist; plist = plist->GetNext()) {
        if (plist->IsEmpty())
            break;
        TESFile *pmaster = plist->GetItem();
        if (pmaster->m_Flags & 1 && pmaster != this) {
            BSSimpleList<char *> *pnamelist = GetMasterList();
            bool bFound = false;
            while (pnamelist && (pnamelist->GetNext() || pnamelist->GetItem())) {
                if (!BSstricmp(pnamelist->GetItem(), pmaster->m_Filename)) {
                    bFound = true;
                    break;
                }
                pnamelist = pnamelist->GetNext();
            }
            if (!bFound) {
                AddMaster(pmaster->GetFilename());
                bchanged = true;
            }
        }
    }
    return bchanged;
}

bool TESFile::DependsOnMaster(const char *apMasterName) {
    BSSimpleList<char *> *pnamelist = GetMasterList();
    if (pnamelist) {
        for (; ;) {
            if (pnamelist->IsEmpty())
                return false;
            if (!BSstricmp(pnamelist->GetItem(), apMasterName))
                return true;
            pnamelist = pnamelist->GetNext();
            if (!pnamelist)
                return false;
        }
    }
    return false;
}

bool TESFile::CheckMastersPresent() {
    BSSimpleList<char *> *plist = GetMasterList();
    if (plist) {
        do {
            if (plist->IsEmpty())
                break;
            if (!TESDataHandler::QInstance().GetListFile(plist->GetItem()))
                return false;
            plist = plist->GetNext();
        } while (plist);
        return true;
    }
    return true;
}

bool TESFile::GetMaster() const {
    return (m_Flags & 1) != 0;
}

void TESFile::SetMaster(bool master) {
    if (master)
        m_Flags |= 1;
    else
        m_Flags &= ~0x1;
}

bool TESFile::GetSmallFile() const {
    return (m_Flags >> 9 & 1) != 0;
}

void TESFile::SetSmallFile(bool master) {
    if (master)
        m_Flags |= 0x200;
    else
        m_Flags &= ~0x200;
}

void TESFile::SetOptimizedFile(bool abVal) {
    if (abVal)
        m_Flags |= 0x10;
    else
        m_Flags &= ~0x10;
}

bool TESFile::GetChecked() const {
    unsigned int flags = m_Flags;
    unsigned int checkedBit = 2;
    return (flags >> checkedBit & 1) != 0;
}

void TESFile::SetChecked(bool checked) {
    if (checked)
        m_Flags |= 4;
    else
        m_Flags &= ~0xC;
}

void TESFile::SetAltered(bool altered) {
    if (altered)
        m_Flags |= 2;
    else
        m_Flags &= ~0x2;
}

void TESFile::SetActive(bool active) {
    if (active)
        m_Flags |= 8;
    else
        m_Flags &= ~0x8;
}

bool TESFile::QDelocalized() const {
    unsigned int flags = m_Flags;
    unsigned int delocalizedBit = 7;
    return (flags >> delocalizedBit & 1) != 0;
}

void TESFile::SetDelocalized(bool abDelocalized) {
    if (abDelocalized)
        m_Flags |= 0x80;
    else
        m_Flags &= ~0x80;
}

bool TESFile::SetFilename(char *newfilename) {
    if (newfilename && BSstrlen(newfilename) < 260) {
        BSstrcpy(m_Filename, 260, newfilename);
        return true;
    }
    return false;
}

void TESFile::TESRewind(bool getform) {
    if (m_pFile)
        m_pFile->Seek(0, NiFile::ms_iSeekSet);
    m_fileoffset = 0;
    m_formoffset = 0;
    m_chunkoffset = 0;
    ourMemset(&m_currentform, 0, 24);
    if (getform) {
        if (!m_currentform.form) {
            if (!ReadFormHeader())
                return;
            ClearCurrentChunk();
            ReadChunkHeader();
        }
        TESForm::GetFormTypeFromFormString(m_currentform.form);
    }
}

unsigned int TESFile::GetOffsetChunk() {
    return m_fileoffset + 24 + m_formoffset;
}

void TESFile::GetTESFormNoRet() {
    if (m_currentform.form == 0 && ReadFormHeader()) {
        m_currentchunkID = NO_CHUNK;
        m_actualChunkSize = 0;
        ReadChunkHeader();
    }
}

ENUM_FORM_ID TESFile::GetTESForm() {
    if (!m_currentform.form) {
        if (!ReadFormHeader())
            return NO_FORM;
        ClearCurrentChunk();
        ReadChunkHeader();
    }
    return TESForm::GetFormTypeFromFormString(m_currentform.form);
}

ENUM_FORM_ID TESFile::QTESForm() {
    return TESForm::GetFormTypeFromFormString(m_currentform.form);
}

ENUM_FORM_ID TESFile::GetFormAtOffset(unsigned int offset) {
    m_pFile->Seek(offset, NiFile::ms_iSeekSet);
    if (!ReadFormHeader())
        return NO_FORM;
    return TESForm::GetFormTypeFromFormString(m_currentform.form);
}

CHUNK_ID TESFile::GetTESChunk() {
    if (m_currentchunkID == NO_CHUNK && !ReadChunkHeader())
        return NO_CHUNK;
    return m_currentchunkID;
}

CHUNK_ID TESFile::QTESChunk() {
    return m_currentchunkID;
}

bool TESFile::GetChunkData(char *apData) {
    return GetChunkData(apData, 0);
}

bool TESFile::GetChunkString(BSFixedString &arOutString) {
    unsigned int size = m_actualChunkSize;
    if (size) {
        MemoryManager::AutoScrapBuffer temp(size, 8);
        const char *pstring = static_cast<const char *>(temp.QPtr());
        GetChunkData(const_cast<char *>(pstring), m_actualChunkSize);
        arOutString << pstring;
    }
    return true;
}

float TESFile::GetPercentage() {
    BSFile *pFile = m_pFile;
    if (!pFile)
        return 0.0f;
    int iValue = pFile->iAuxTrueFilePos;
    if (pFile->iAuxTrueFilePos == -1)
        iValue = pFile->QTrueFilePos();
    return static_cast<float>(static_cast<unsigned int>(iValue)) / m_filesize;
}

void TESFile::ClearCompileIndex() {
    cCompileIndex = 255;
}

unsigned char TESFile::GetCompileIndex() {
    return cCompileIndex;
}

bool TESFile::IsCompiledFile() const {
    return cCompileIndex != 255;
}

bool TESFile::CheckValidIDForSmallFile(unsigned int auiFormID) {
    return (auiFormID & 0xFFF000) == 0;
}

FORM_GROUP *TESFile::GetCurrentGroup() {
    return m_grouplist.GetItem();
}

BSSimpleList<FORM_GROUP *> *TESFile::GetGroupList() {
    return &m_grouplist;
}

void TESFile::StartGroup(FORM *apNewGroupData) {
    if (apNewGroupData) {
        OpenGroup(apNewGroupData);
        if (m_pFile) {
            FORM_GROUP *const pItem = m_grouplist.GetItem();
            m_pFile->Seek(0, NiFile::ms_iSeekEnd);
            pItem->iGroupOffset = static_cast<unsigned int>(m_pFile->iAuxTrueFilePos != -1 ? m_pFile->iAuxTrueFilePos :
                m_pFile->QTrueFilePos());
            EasyWrite(pItem, 24);
            ++fileHeaderInfo.iFormCount;
        }
    }
}

void TESFile::EndGroup() {
    FORM_GROUP *pgroup = m_grouplist.GetItem();
    if (pgroup) {
        if (m_pFile) {
            m_pFile->Seek(0, NiFile::ms_iSeekEnd);
            __int64 position = m_pFile->Tell();
            pgroup->GroupData.length = static_cast<int>(position) - static_cast<int>(pgroup->iGroupOffset);
            m_pFile->Seek(pgroup->iGroupOffset, NiFile::ms_iSeekSet);
            EasyWrite(pgroup, 24);
        }
        CloseGroup();
    }
}

bool TESFile::CurrentGroupMayContainForm(TESForm *apForm) {
    if (apForm && m_grouplist.GetItem())
        return apForm->BelongsInGroup(reinterpret_cast<FORM *>(m_grouplist.GetItem()), true, false);
    else
        return false;
}

bool TESFile::NextGroup() {
    if (m_currentform.form == formEnumString[2].iFormString) {
        m_currentform.length -= 24;
        m_currentform.form = 0;
        return GetNextForm();
    }
    return false;
}

bool TESFile::TakeOwnership() {
    return false;
}

bool TESFile::TakeFileOwnership(char *apFilename) {
    return false;
}

bool TESFile::IsFileVersionTooHigh() {
    bool bResult = false;
    if (1.0f < fileHeaderInfo.fVersion)
        bResult = true;
    return bResult;
}

char *TESFile::GetDecompressedBuffer() {
    if (!pDecompressedFormBuffer)
        DecompressCurrentForm();
    return pDecompressedFormBuffer;
}

void TESFile::FreeDecompressedBuffer() {
    if (pDecompressedFormBuffer) {
        pDecompressedFormBuffer = 0;
        iDecompressedFormBufferSize = 0;
    }
}

void TESFile::ClearThreadSafeFiles() {
    AutoMemContext tempMemContext44(MC_GAME_MASTERFILE, true, __FILE__, __LINE__);

    if (ThreadSafeFileMap.QSize() > 0) {
        auto clearFn = [](unsigned int, TESFile *apFile) -> BSContainer::ForEachResult {
            delete apFile;
            return BSContainer::Continue;
        };
        ThreadSafeFileMap.ClearEach(clearFn, true);
    }
}

TESFile *TESFile::GetThreadSafeParent() {
    TESFile *pretfile = pThreadSafeParent;
    while (pretfile && pretfile->pThreadSafeParent)
        pretfile = pretfile->pThreadSafeParent;
    return pretfile;
}

void TESFile::CopyThreadSafeParentAuxBuffer() {}

void TESFile::ClearAuxBuffer() {}

bool TESFile::AddAuxBuffer(unsigned int aiMinIndex, unsigned int aiMaxIndex) {
    return true;
}

void TESFile::SetTempIDOwner(bool abVal) {
    if (abVal)
        m_Flags |= 0x20;
    else
        m_Flags &= ~0x20;
}

void TESFile::RemoveFromOwnedIDMap() {
    AutoMemContext tempMemContext(MC_GAME_MASTERFILE, false, __FILE__, __LINE__);
    if (m_Flags & 0x20) {
        m_Flags &= ~0x20;
        if (!--iOwnerFileCount) {
            pOwnedTempIDMap->RemoveAll();
            delete pOwnedTempIDMap;
            pOwnedTempIDMap = 0;
        } else {
            NiTPrimitiveArray<unsigned int> ownedIDs(100, 100);
            unsigned int iindex = 0;
            void *iter = pOwnedTempIDMap->GetFirstPos();
            while (iter) {
                unsigned int iid;
                TESFile *pfile;
                pOwnedTempIDMap->GetNext(iter, iid, pfile);
                if (pfile == this)
                    ownedIDs.SetAtGrow(iindex++, iid);
            }
            for (unsigned int i = 0; i < iindex; ++i)
                pOwnedTempIDMap->RemoveAt(ownedIDs.GetAt(i));
        }
    }
}

bool TESFile::GetTempIDCanLoadFromFile(unsigned int aiID, TESFile *apFile) {
    bool bretval = true;
    if (pOwnedTempIDMap && aiID) {
        NiTMap<unsigned int, TESFile *> *table = pOwnedTempIDMap;
        unsigned int uiIndex = table->KeyToHashIndex(aiID);
        for (NiTMapItem<unsigned int, TESFile *> *pkItem = table->m_ppkHashTable[uiIndex]; pkItem; pkItem = pkItem->m_pkNext) {
            if (table->IsKeysEqual(aiID, pkItem->m_key)) {
                TESFile *pownerfile = pkItem->m_val;
                if (pownerfile) {
                    TESFile *pcheckfile = apFile->pThreadSafeParent;
                    if (pcheckfile) {
                        bool bResult = false;
                        while (!bResult) {
                            if (!pcheckfile->pThreadSafeParent)
                                bResult = true;
                            else
                                pcheckfile = pcheckfile->pThreadSafeParent;
                        }
                    }
                    if (pownerfile != (!pcheckfile ? apFile : pcheckfile))
                        bretval = false;
                }
                break;
            }
        }
    }
    return bretval;
}

TESFile *TESFile::GetFileForTempID(unsigned int aiID) {
    NiTMap<unsigned int, TESFile *> *pOwnedTempIDMap2 = pOwnedTempIDMap;
    if (pOwnedTempIDMap2) {
        unsigned int uiKeyToHashIndex = pOwnedTempIDMap2->KeyToHashIndex(aiID);
        for (NiTMapItem<unsigned int, TESFile *> *pTMapItem = pOwnedTempIDMap2->m_ppkHashTable[uiKeyToHashIndex]; pTMapItem; pTMapItem =
            pTMapItem->m_pkNext) {
            if (pOwnedTempIDMap2->IsKeysEqual(aiID, pTMapItem->m_key))
                return pTMapItem->m_val;
        }
    }
    return 0;
}

namespace {

void *scrapMalloc(void *apBuffer, unsigned int auiValue, unsigned __int64 aiValue) {
    return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiValue * aiValue, 8);
}

void scrapFree(void *apBuffer, void *apBuffer2) {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apBuffer2);
}

}  // namespace

unsigned int TESFile::GetTempOffsetForCell(TESObjectCELL *apCell) const {
    BSTArray<InteriorCellOffsetDataStruct> *table = pInteriorCellOffsetData;
    unsigned int uiret = 0;
    unsigned int uicount = table->QSize();
    unsigned int i = 0;
    do {
        if (i >= uicount)
            break;
        InteriorCellOffsetDataStruct *entry = &(&table->GetFirst())[i];
        if (entry->uiCellID == apCell->GetFormID())
            uiret = entry->uiTempOffset;
        ++i;
    } while (!uiret);
    return uiret;
}

unsigned int TESFile::GetInteriorOffsetForCell(TESObjectCELL *apCell) const {
    BSTArray<InteriorCellOffsetDataStruct> *table = pInteriorCellOffsetData;
    unsigned int uiret = 0;
    unsigned int uicount = table->QSize();
    unsigned int i = uiret;
    do {
        if (i >= uicount)
            break;
        InteriorCellOffsetDataStruct *r = &(&table->GetFirst())[i];
        if (r->uiCellID == apCell->GetFormID())
            uiret = r->uiInteriorOffset;
        ++i;
    } while (!uiret);
    return uiret;
}

TESPageCache::~TESPageCache() {}

const BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount> &TESPageCache::QCache() const {
    return spCache;
}
