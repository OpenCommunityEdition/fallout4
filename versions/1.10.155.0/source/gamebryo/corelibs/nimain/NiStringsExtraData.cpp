#include <string.h>
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nistringsextradata.h"

void * _NiMalloc(unsigned __int64 stSizeInBytes);
void _NiFree(void * pvMem);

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

namespace CreateNS_NiStringsExtraData {

NiObject *Create() {
    return NiStringsExtraData::CreateObject();
}

}  // namespace CreateNS_NiStringsExtraData

void NiStringsExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiStringsExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}
