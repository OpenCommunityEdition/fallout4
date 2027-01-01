#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nistringsextradata.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

void * _NiMalloc(unsigned __int64 stSizeInBytes);
void _NiFree(void * pvMem);
void *_NiMalloc(unsigned __int64);
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiStringsExtraData::NiStringsExtraData(unsigned int uiSize, char const *const *ppcValue) {
    m_ppcValue = 0;
    m_uiSize = 0;
    SetArray(uiSize, ppcValue);
}

bool NiStringsExtraData::SetValue(unsigned int uiIndex, char *pcValue) {
    if (uiIndex < m_uiSize) {
        if (m_ppcValue[uiIndex]) {
            _NiFree(m_ppcValue[uiIndex]);
            m_ppcValue[uiIndex] = 0;
        }
        if (pcValue && strlen(pcValue)) {
            unsigned __int64 uiLen = strlen(pcValue) + 1;
            m_ppcValue[uiIndex] = static_cast<char *>(_NiMalloc(uiLen));
            strcpy_s(m_ppcValue[uiIndex], uiLen, pcValue);
        }
        return true;
    }
    return false;
}

char *NiStringsExtraData::GetValue(unsigned int uiIndex) const {
    if (uiIndex < m_uiSize)
        return m_ppcValue[uiIndex];
    return 0;
}

NiObject *NiStringsExtraData::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_EXTRADATA, true, __FILE__, __LINE__);
    NiStringsExtraData *pStringsExtraData = new NiStringsExtraData;
    CopyMembers(pStringsExtraData, kCloning);
    return pStringsExtraData;
}

void NiStringsExtraData::CopyMembers(NiStringsExtraData *pDest, NiCloningProcess &kCloning) {
    unsigned int i;
    unsigned __int64 uiLen;
    NiExtraData::CopyMembers(pDest, kCloning);
    if (m_ppcValue && m_uiSize > 0) {
        pDest->m_uiSize = m_uiSize;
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

namespace CreateNS_NiStringsExtraData {

NiObject *Create() {
    return NiStringsExtraData::CreateObject();
}

}  // namespace CreateNS_NiStringsExtraData

void NiStringsExtraData::LoadBinary(NiStream &kStream) {
    NiExtraData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uiSize);
    if (m_uiSize != 0) {
        m_ppcValue = static_cast<char **>(_NiMalloc(static_cast<unsigned __int64>(m_uiSize) << 3));
        for (unsigned int i = 0; i < m_uiSize; ++i) {
            m_ppcValue[i] = 0;
            kStream.LoadCString(m_ppcValue[i]);
        }
    } else {
        m_ppcValue = 0;
    }
}

void NiStringsExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiStringsExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

void NiStringsExtraData::SaveBinary(NiStream &kStream) {
    NiExtraData::SaveBinary(kStream);
    NiBinaryStream *stream = &kStream.Ostr();
    stream->Write(&m_uiSize, 4);
    for (unsigned int i = 0; i < m_uiSize; ++i)
        kStream.SaveCString(m_ppcValue[i]);
}

bool NiStringsExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    if (m_uiSize != static_cast<NiStringsExtraData *>(pObject)->m_uiSize)
        return false;
    if ((m_ppcValue && !static_cast<NiStringsExtraData *>(pObject)->m_ppcValue) || (!m_ppcValue
        && static_cast<NiStringsExtraData *>(pObject)->m_ppcValue))
        return false;
    if (m_ppcValue) {
        for (unsigned int i = 0; i < m_uiSize; ++i) {
            if ((m_ppcValue[i] && !static_cast<NiStringsExtraData *>(pObject)->m_ppcValue[i]) || (!m_ppcValue[i]
                && static_cast<NiStringsExtraData *>(pObject)->m_ppcValue[i]))
                return false;
            if (m_ppcValue[i] && strcmp(m_ppcValue[i], static_cast<NiStringsExtraData *>(pObject)->m_ppcValue[i]))
                return false;
        }
    }
    return true;
}
