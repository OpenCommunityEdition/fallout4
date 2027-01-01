#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niintegersextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

#undef BS_FILE
#define BS_FILE "NiIntegersExtraData.cpp"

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

NiObject *NiIntegersExtraData::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_EXTRADATA, true, BS_FILE, 86);
    NiIntegersExtraData *pkObject = new NiIntegersExtraData;
    CopyMembers(pkObject, kCloning);
    return pkObject;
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

NiObject *NiIntegersExtraData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_EXTRADATA, true, BS_FILE, 117);
    return new NiIntegersExtraData;
}

void NiIntegersExtraData::LoadBinary(NiStream &kStream) {
    NiExtraData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uiSize);
    if (m_uiSize) {
        m_piValue = static_cast<int *>(_NiMalloc(static_cast<unsigned __int64>(m_uiSize) * 4));
        NiStreamLoadBinary(kStream, m_piValue, static_cast<unsigned __int64>(m_uiSize));
    } else {
        m_piValue = 0;
    }
}

void NiIntegersExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiIntegersExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

bool NiIntegersExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    if (m_uiSize != static_cast<NiIntegersExtraData *>(pObject)->m_uiSize)
        return false;
    if ((m_piValue && !static_cast<NiIntegersExtraData *>(pObject)->m_piValue) || (!m_piValue
        && static_cast<NiIntegersExtraData *>(pObject)->m_piValue))
        return false;
    if (m_piValue) {
        for (unsigned int i = 0; i < m_uiSize; ++i) {
            if (m_piValue[i] != static_cast<NiIntegersExtraData *>(pObject)->m_piValue[i])
                return false;
        }
    }
    return true;
}
