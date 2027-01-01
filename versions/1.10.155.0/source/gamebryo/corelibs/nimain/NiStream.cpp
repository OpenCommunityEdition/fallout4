#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "bscore/bscriticalsection.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bscore/win32/bsstring_win32.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectgroup.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointermap.h"
#include "gamebryo/corelibs/nimain/nitstringmap.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nifile.h"
#include "gamebryo/corelibs/nisystem/nimemstream.h"
#include "gamebryo/corelibs/nisystem/nipath.h"
#include "gamebryo/corelibs/nisystem/nisearchpath.h"

extern __declspec(thread) BSScrapArray<unsigned int> *pLinkIDAS;
extern __declspec(thread) BSScrapArray<unsigned int> *pLinkIDBlocksAS;

BSCriticalSection NiStream::ms_kCleanupCriticalSection;

BSStreamHeader::BSStreamHeader() : uiVersion(130) {
    pAuthor[0] = 0;
    pProcessScript[0] = 0;
    pExportScript[0] = 0;
}

void NiStream::_SDMShutdown() {
    delete ms_pkLoaders;
    delete ms_pkPostProcessFunctions;
}

bool NiStream::GetSaveAsLittleEndian() {
    return m_bSaveLittleEndian;
}

void NiStream::SetSaveAsLittleEndian(bool bLittle) {
    m_bSaveLittleEndian = bLittle;
}

bool NiStream::GetSourceIsLittleEndian() {
    return m_bSourceIsLittleEndian;
}

NiStream::~NiStream() {
    delete m_pkIstr;
    delete m_pkOstr;
    RemoveAllObjects();
}

void NiStream::SetLastError(unsigned int error) {
    m_uiLastError = error;
}

void NiStream::InsertObject(NiObject *pkObject) {
    m_kTopObjects.Add(NiPointer<NiObject>(pkObject));
}

void NiStream::RemoveObject(NiObject *pkObject) {
    unsigned int i = m_kTopObjects.GetSize();
    for (unsigned int uiIndex = 0; uiIndex < i; ++uiIndex) {
        if (pkObject == m_kTopObjects.GetAt(uiIndex)) {
            m_kTopObjects.RemoveAt(uiIndex);
            break;
        }
    }
}

void NiStream::ChangeObject(NiObject *pkNewObject) {
    m_kObjects.SetAt(m_uiLoad, NiPointer<NiObject>(pkNewObject));
}

NiObject *NiStream::ResolveLinkID() {
    unsigned int uiLinkID;
    NiBinaryStream *pBinaryStream = &Istr();
    pBinaryStream->Read(&uiLinkID, 4);
    unsigned int uiValue = uiLinkID;
    if (uiValue == 0xFFFFFFFF)
        return 0;
    return m_kObjects.GetBase()[uiValue];
}

NiObject *NiStream::GetObjectFromLinkID() {
    unsigned int uiLinkIndex = m_uiLinkIndex;
    m_uiLinkIndex = uiLinkIndex + 1;
    if ((*pLinkIDAS)[uiLinkIndex] == 0xFFFFFFFF)
        return 0;
    return m_kObjects.GetBase()[(*pLinkIDAS)[uiLinkIndex]];
}

unsigned int NiStream::GetNumberOfLinkIDs() {
    unsigned int uiLinkBlockIndex = m_uiLinkBlockIndex;
    m_uiLinkBlockIndex = uiLinkBlockIndex + 1;
    return (*pLinkIDBlocksAS)[uiLinkBlockIndex];
}

void NiStream::SetNumberOfLinkIDs(unsigned int uiLinks) {
    pLinkIDBlocksAS->Add(uiLinks);
}

void NiStream::RTTIError(const char *pcRTTI) {
    m_uiLastError = 5;
    strcpy_s(m_acLastErrorMessage, 260, pcRTTI);
    strcat_s(m_acLastErrorMessage, 260, ": cannot find create function.");
}

unsigned int NiStream::GetIDFromGroup(NiObjectGroup *pkGroup) const {
    for (unsigned int uiGroup = 0; uiGroup < m_kGroups.QSize(); ++uiGroup) {
        if (pkGroup == m_kGroups[uiGroup])
            return uiGroup;
    }
    return 0;
}

bool NiStream::Load(char *apcBuffer, unsigned __int64 auiBufferSize) {
    NiMemStream kIstr(apcBuffer, auiBufferSize);
    return Load(&kIstr);
}

bool NiStream::Load(NiBinaryStream *pkIstr) {
    bool bresult = false;
    if (!*pkIstr) {
        m_pkIstr = 0;
    } else {
        m_pkIstr = pkIstr;
        bresult = LoadStream();
        m_pkIstr = 0;
    }
    return bresult;
}

int NiStream::RegisterLoader(const char *pcName, NiObject * (*pfnFunc)()) {
    ms_pkLoaders->SetAt(pcName, pfnFunc);
    return 0;
}

void NiStream::UnregisterLoader(const char *pcClassName) {
    ms_pkLoaders->RemoveAt(pcClassName);
}

void NiStream::SetSelectiveUpdateFlagsForOldVersions() {
}

void NiStream::SaveTopLevelObjects() {
    unsigned int uiSize = m_kTopObjects.GetSize();
    NiStreamSaveBinary(*this, uiSize);
    for (unsigned int i = 0; i < uiSize; ++i)
        SaveLinkID(m_kTopObjects.GetBase()[i]);
}

unsigned __int64 NiStream::PreSaveObjectSizeTable() {
    unsigned __int64 uiOffset = Ostr().GetPosition();
    unsigned int uiStandInValue = 0;
    for (unsigned int ui = 0; ui < m_kObjects.GetSize(); ++ui) {
        NiBinaryStream *output = &Ostr();
        output->Write(&uiStandInValue, 4);
    }
    return uiOffset;
}

bool NiStream::SaveObjectSizeTable(unsigned __int64 auiStartOffset) {
    unsigned __int64 written = Ostr().GetPosition() - auiStartOffset;
    Ostr().Seek(-written);
    for (unsigned int ui = 0; ui < m_kObjectSizes.GetSize(); ++ui) {
        unsigned int uiObjectSize = m_kObjectSizes.GetBase()[ui];
        NiBinaryStream *s = &Ostr();
        s->Write(&uiObjectSize, 4);
    }
    return true;
}

void NiStream::SaveFixedStringTable() {
    NiStreamSaveBinary(*this, m_kFixedStrings.GetSize());
    unsigned __int64 stMaxLength = 0;
    for (unsigned short us = 0; us < m_kFixedStrings.GetSize(); ++us) {
        unsigned __int64 stLength = m_kFixedStrings.GetBase()[us].QLength();
        if (stLength > stMaxLength)
            stMaxLength = stLength;
    }
    unsigned int uiMaxLength = stMaxLength;
    NiStreamSaveBinary(*this, uiMaxLength);
    for (unsigned short uiValue = 0; uiValue < m_kFixedStrings.GetSize(); ++uiValue) {
        const BSFixedString &kString = m_kFixedStrings.GetAt(uiValue);
        unsigned int uiLength = kString.QLength();
        const char *pcString = kString.QString();
        NiStreamSaveBinary(*this, uiLength);
        if (uiLength)
            NiStreamSaveBinary(*this, pcString, uiLength);
    }
}

void NiStream::RegisterObjects() {
    for (unsigned int i = 0; i < m_kTopObjects.GetSize(); ++i)
        m_kTopObjects.GetBase()[i]->RegisterStreamables(*this);
}

bool NiStream::Save(const char *pcFileName) {
    BSstrcpy(m_acFileName, 260, pcFileName);
    NiPath::Standardize(m_acFileName);
    if (m_acFileName && m_acFileName[0]) {
        strncpy_s(m_acFilePath, 260, m_acFileName, 259);
        NiPath::Standardize(m_acFilePath);
    } else {
        m_acFilePath[0] = '\0';
    }
    NiFile *pkOstr = NiFile::GetFile(m_acFileName, NiFile::WRITE_ONLY, 32768);
    if (pkOstr) {
        if (*pkOstr) {
            bool bResult = Save(pkOstr);
            delete pkOstr;
            return bResult;
        }
        delete pkOstr;
    }
    return false;
}

bool NiStream::Save(char *&apcBuffer, unsigned __int64 &auiBufferSize) {
    NiMemStream kMemStream;
    bool bSave = Save(&kMemStream);
    auiBufferSize = kMemStream.GetSize();
    apcBuffer = static_cast<char *>(kMemStream.Str());
    return bSave;
}

bool NiStream::Save(NiBinaryStream *pcFileName) {
    m_pkOstr = pcFileName;
    bool bSaveStream = SaveStream();
    m_pkOstr = 0;
    return bSaveStream;
}

void NiStream::FreeLoadData() {
    ms_kCleanupCriticalSection.Lock();
    m_kObjects.RemoveAll();
    m_uiLinkIndex = 0;
    m_uiLinkBlockIndex = 0;
    ms_kCleanupCriticalSection.Unlock();
}

void NiStream::LoadFixedString(BSFixedString &kString) {
    unsigned int uiStringID;
    NiStreamLoadBinary(*this, uiStringID);
    if (uiStringID == 0xFFFFFFFF) {
        kString = BSFixedString(0);
        return;
    }
    kString = m_kFixedStrings.GetAt(uiStringID);
}

unsigned int NiStream::GetVersionFromString(const char *pcVersionString) {
    char acVS[16];
    char * pcD;
    strcpy_s(acVS, 16, pcVersionString);
    int iShift = 24;
    unsigned int uiVersion = 0;
    char * pcContext = strtok_s(acVS, ".", &pcD);
    while (pcContext) {
        uiVersion |= atoi(pcContext) << iShift;
        iShift -= 8;
        pcContext = strtok_s(0, ".", &pcD);
    }
    return uiVersion;
}

void NiStream::SetTexture(NiTexture *pkTexture) {
    ITextureDB::QInstancePtr()->SetTexture(pkTexture);
}

void NiStream::GetTexture(const char *pcURL, NiPointer<NiTexture> &arTexture) const {
    ITextureDB::QInstancePtr()->GetTexture(pcURL, arTexture);
}

void NiStream::SetSearchPath(NiSearchPath *) {
}

bool NiStream::GetNextSearchPath(char *pcPath, unsigned int) {
    if (bUseDefaultPath) {
        strncpy_s(pcPath, 260, m_acFilePath, 259);
        bUseDefaultPath = false;
        return true;
    }
    return false;
}

void NiStream::SetFilePath(const char *pcFilePath) {
    if (pcFilePath && *pcFilePath) {
        strncpy_s(m_acFilePath, 260, pcFilePath, 259);
        NiPath::Standardize(&m_acFilePath[0]);
    } else {
        m_acFilePath[0] = '\0';
    }
}
