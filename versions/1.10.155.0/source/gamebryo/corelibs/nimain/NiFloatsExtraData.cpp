#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nifloatsextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

NiFloatsExtraData::NiFloatsExtraData(unsigned int uiSize, const float *pfValue) {
    m_pfValue = 0;
    SetArray(uiSize, pfValue);
}

void NiFloatsExtraData::SetArray(unsigned int uiSize, const float *pfValue) {
    _NiFree(m_pfValue);
    if (pfValue && uiSize) {
        m_uiSize = uiSize;
        m_pfValue = static_cast<float *>(_NiMalloc(static_cast<unsigned __int64>(uiSize) << 2));
        for (unsigned int i = 0; i < uiSize; ++i)
            m_pfValue[i] = pfValue[i];
    } else {
        m_uiSize = 0;
        m_pfValue = 0;
    }
}

bool NiFloatsExtraData::SetValue(unsigned int uiIndex, float fValue) {
    if (uiIndex < m_uiSize) {
        m_pfValue[uiIndex] = fValue;
        return true;
    }
    return false;
}

float NiFloatsExtraData::GetValue(unsigned int uiIndex) const {
    if (uiIndex < m_uiSize)
        return m_pfValue[uiIndex];
    return 0.0f;
}

void NiFloatsExtraData::CopyMembers(NiFloatsExtraData *pDest, NiCloningProcess &kCloning) {
    NiExtraData::CopyMembers(pDest, kCloning);
    if (m_pfValue && m_uiSize) {
        pDest->m_uiSize = m_uiSize;
        pDest->m_pfValue = static_cast<float *>(_NiMalloc(static_cast<unsigned __int64>(m_uiSize) * 4));
        for (unsigned int i = 0; i < m_uiSize; ++i)
            pDest->m_pfValue[i] = m_pfValue[i];
    } else {
        pDest->m_pfValue = 0;
        pDest->m_uiSize = 0;
    }
}

namespace CreateNS_NiFloatsExtraData {

NiObject *Create() {
    return NiFloatsExtraData::CreateObject();
}

}  // namespace CreateNS_NiFloatsExtraData

void NiFloatsExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiFloatsExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

bool NiFloatsExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    if (m_uiSize != static_cast<NiFloatsExtraData *>(pObject)->m_uiSize)
        return false;
    if (m_pfValue && !static_cast<NiFloatsExtraData *>(pObject)->m_pfValue)
        return false;
    if (!m_pfValue && static_cast<NiFloatsExtraData *>(pObject)->m_pfValue)
        return false;
    if (m_pfValue) {
        for (unsigned int i = 0; i < m_uiSize; ++i) {
            if (m_pfValue[i] != static_cast<NiFloatsExtraData *>(pObject)->m_pfValue[i])
                return false;
        }
    }
    return true;
}
