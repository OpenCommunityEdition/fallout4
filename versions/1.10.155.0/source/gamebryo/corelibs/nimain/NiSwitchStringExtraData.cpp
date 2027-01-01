#include <string.h>
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/niswitchstringextradata.h"

NiSwitchStringExtraData::NiSwitchStringExtraData(unsigned int uiSize, const char **ppcValue, int iIndex) {
    m_ppcValue = 0;
    SetValue(uiSize, ppcValue, iIndex);
}

namespace CreateNS_NiSwitchStringExtraData {

NiObject *Create() {
    return NiSwitchStringExtraData::CreateObject();
}

}  // namespace CreateNS_NiSwitchStringExtraData

void NiSwitchStringExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiSwitchStringExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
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
            if (m_ppcValue[i] && strcmp(m_ppcValue[i], static_cast<NiSwitchStringExtraData *>(pObject)->m_ppcValue[i]) != 0)
                return false;
        }
    }
    return true;
}
