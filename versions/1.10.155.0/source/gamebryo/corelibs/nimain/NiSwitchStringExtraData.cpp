#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/niswitchstringextradata.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

#undef BS_FILE
#define BS_FILE "NiSwitchStringExtraData.cpp"
void *_NiMalloc(unsigned __int64);

NiSwitchStringExtraData::NiSwitchStringExtraData(unsigned int uiSize, const char **ppcValue, int iIndex) {
    m_ppcValue = 0;
    SetValue(uiSize, ppcValue, iIndex);
}

NiObject *NiSwitchStringExtraData::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_EXTRADATA, true, BS_FILE, 84);
    NiSwitchStringExtraData *pkObject = new NiSwitchStringExtraData;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}

void NiSwitchStringExtraData::CopyMembers(NiSwitchStringExtraData *pDest, NiCloningProcess &kCloning) {
    unsigned int i;
    unsigned __int64 uiLen;
    NiExtraData::CopyMembers(pDest, kCloning);
    if (m_ppcValue && m_uiSize > 0) {
        pDest->m_uiSize = m_uiSize;
        if (m_iIndex > -1 && m_iIndex < static_cast<int>(m_uiSize))
            pDest->m_iIndex = m_iIndex;
        else
            pDest->m_iIndex = -1;
        pDest->m_ppcValue = static_cast<char **>(_NiMalloc(static_cast<unsigned __int64>(m_uiSize) * 8));
        for (i = 0; i < m_uiSize; ++i) {
            if (m_ppcValue[i]) {
                uiLen = strlen(m_ppcValue[i]) + 1;
                pDest->m_ppcValue[i] = static_cast<char *>(_NiMalloc(uiLen));
                BSstrcpy(pDest->m_ppcValue[i], uiLen, m_ppcValue[i]);
            } else {
                pDest->m_ppcValue[i] = 0;
            }
        }
    } else {
        pDest->m_ppcValue = 0;
        pDest->m_uiSize = 0;
    }
}

namespace CreateNS_NiSwitchStringExtraData {

NiObject *Create() {
    return NiSwitchStringExtraData::CreateObject();
}

}  // namespace CreateNS_NiSwitchStringExtraData

void NiSwitchStringExtraData::LoadBinary(NiStream &kStream) {
    NiExtraData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uiSize);
    if (m_uiSize != 0) {
        m_ppcValue = static_cast<char **>(_NiMalloc(static_cast<unsigned __int64>(m_uiSize) << 3));
        for (unsigned int i = 0; i < m_uiSize; ++i)
            kStream.LoadCString(m_ppcValue[i]);
    } else {
        m_ppcValue = 0;
    }
    NiStreamLoadBinary(kStream, m_iIndex);
}

void NiSwitchStringExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiSwitchStringExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

void NiSwitchStringExtraData::SaveBinary(NiStream &kStream) {
    NiExtraData::SaveBinary(kStream);
    NiBinaryStream *writer = &kStream.Ostr();
    writer->Write(&m_uiSize, 4);
    for (unsigned int i = 0; i < m_uiSize; ++i)
        kStream.SaveCString(m_ppcValue[i]);
    writer = &kStream.Ostr();
    writer->Write(&m_iIndex, 4);
}

bool NiSwitchStringExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    if (m_uiSize != static_cast<NiSwitchStringExtraData *>(pObject)->m_uiSize)
        return false;
    if (m_iIndex != static_cast<NiSwitchStringExtraData *>(pObject)->m_iIndex)
        return false;
    if ((m_ppcValue && !static_cast<NiSwitchStringExtraData *>(pObject)->m_ppcValue) || (!m_ppcValue
        && static_cast<NiSwitchStringExtraData *>(pObject)->m_ppcValue))
        return false;
    if (m_ppcValue) {
        for (unsigned int i = 0; i < m_uiSize; ++i) {
            if ((m_ppcValue[i] && !static_cast<NiSwitchStringExtraData *>(pObject)->m_ppcValue[i]) || (!m_ppcValue[i]
                && static_cast<NiSwitchStringExtraData *>(pObject)->m_ppcValue[i]))
                return false;
            if (m_ppcValue[i] && strcmp(m_ppcValue[i], static_cast<NiSwitchStringExtraData *>(pObject)->m_ppcValue[i]))
                return false;
        }
    }
    return true;
}
