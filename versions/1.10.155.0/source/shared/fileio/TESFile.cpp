#include "bscore/bssimplelist.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfile.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nisystem/nifile.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"

SettingT<INISettingCollection> fMasterFilePreLoadMB("fMasterFilePreLoadMB:General", 40.0f);
SettingT<INISettingCollection> bEnableFileStreamerForESM("bEnableFileStreamerForESM:General", true);
SettingT<INISettingCollection> iESMFileStreamerPriority("iESMFileStreamerPriority:General", 1);

unsigned short TESFile::GetFileFormVersion() {
    return 131;
}

bool TESFile::CreateTES(NiFile::OpenMode accessmode) {
    return CreateTES(m_Path, m_Filename, accessmode);
}

void TESFile::SetMaster(bool master) {
    if (master)
        m_Flags |= 1;
    else
        m_Flags &= ~0x1;
}

ENUM_FORM_ID TESFile::QTESForm() {
    return TESForm::GetFormTypeFromFormString(m_currentform.form);
}

CHUNK_ID TESFile::QTESChunk() {
    return m_currentchunkID;
}

FORM_GROUP *TESFile::GetCurrentGroup() {
    return m_grouplist.GetItem();
}

BSSimpleList<FORM_GROUP *> *TESFile::GetGroupList() {
    return &m_grouplist;
}

bool TESFile::TakeOwnership() {
    return false;
}

bool TESFile::TakeFileOwnership(char *apFilename) {
    return false;
}

void TESFile::FreeDecompressedBuffer() {
    if (pDecompressedFormBuffer) {
        pDecompressedFormBuffer = 0;
        iDecompressedFormBufferSize = 0;
    }
}

const BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount> &TESPageCache::QCache() const {
    return spCache;
}
