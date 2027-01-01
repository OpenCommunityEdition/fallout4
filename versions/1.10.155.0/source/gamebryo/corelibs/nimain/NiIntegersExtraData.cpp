#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niintegersextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

NiIntegersExtraData::NiIntegersExtraData(unsigned int uiSize, const int *piValue) {
    m_piValue = 0;
    SetArray(uiSize, piValue);
}

void NiIntegersExtraData::SetArray(unsigned int uiSize, const int *piValue) {
    _NiFree(m_piValue);
    if (piValue && uiSize) {
        m_uiSize = uiSize;
        m_piValue = static_cast<int *>(_NiMalloc(static_cast<unsigned __int64>(uiSize) * 4));
        if (uiSize) {
            for (unsigned int i = 0; i < uiSize; ++i)
                m_piValue[i] = piValue[i];
        }
    } else {
        m_uiSize = 0;
        m_piValue = 0;
    }
}

bool NiIntegersExtraData::SetValue(unsigned int uiIndex, int iValue) {
    if (uiIndex < m_uiSize) {
        m_piValue[uiIndex] = iValue;
        return true;
    }
    return false;
}

int NiIntegersExtraData::GetValue(unsigned int uiIndex) const {
    if (uiIndex < m_uiSize)
        return m_piValue[uiIndex];
    return 0;
}

void NiIntegersExtraData::CopyMembers(NiIntegersExtraData *pDest, NiCloningProcess &kCloning) {
    NiExtraData::CopyMembers(pDest, kCloning);
    if (m_piValue && m_uiSize) {
        pDest->m_uiSize = m_uiSize;
        pDest->m_piValue = static_cast<int *>(_NiMalloc(static_cast<unsigned __int64>(m_uiSize) * 4));
        for (unsigned int i = 0; i < m_uiSize; ++i)
            pDest->m_piValue[i] = m_piValue[i];
    } else {
        pDest->m_piValue = 0;
        pDest->m_uiSize = 0;
    }
}

namespace CreateNS_NiIntegersExtraData {

NiObject *Create() {
    return NiIntegersExtraData::CreateObject();
}

}  // namespace CreateNS_NiIntegersExtraData

void NiIntegersExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiIntegersExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}
