#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niintegersextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void * _NiMalloc(unsigned __int64 stSizeInBytes);
void _NiFree(void * pvMem);

NiIntegersExtraData::NiIntegersExtraData(unsigned int uiSize, const int *piValue) {
    m_piValue = 0;
    SetArray(uiSize, piValue);
}

void NiIntegersExtraData::SetArray(unsigned int uiSize, const int *piValue) {
    _NiFree(m_piValue);
    if (piValue && uiSize != 0) {
        m_uiSize = uiSize;
        m_piValue = static_cast<int *>(_NiMalloc(static_cast<unsigned __int64>(uiSize) * 4));
        if (uiSize != 0) {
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
