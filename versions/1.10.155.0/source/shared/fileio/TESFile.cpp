#include "bscore/bssimplelist.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfile.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "gamebryo/corelibs/nisystem/nifile.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"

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

bool TESFile::OpenTES(NiFile::OpenMode accessmode, bool lock) {
    return OpenTES(m_Path, m_Filename, accessmode, lock);
}

unsigned int TESFile::GetIndexCount() {
    return iMasterCount;
}

void TESFile::ClearMasters() {
    ClearMasterLists();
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

void TESFile::SetDelocalized(bool abDelocalized) {
    if (abDelocalized)
        m_Flags |= 0x80;
    else
        m_Flags &= ~0x80;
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

TESPageCache::~TESPageCache() {}

const BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount> &TESPageCache::QCache() const {
    return spCache;
}
