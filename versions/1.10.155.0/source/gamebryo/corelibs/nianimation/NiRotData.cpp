#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nirotdata.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiRotData::NiRotData() {
    m_uiNumKeys = 0;
    m_pkKeys = 0;
    m_eType = NiAnimationKey::NOINTERP;
    m_ucKeySize = 0;
}

void NiRotData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    if (m_uiNumKeys > 0) {
        NiRotKey * adjustedKeys = m_pkKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::POSKEY, m_eType, *reinterpret_cast<NiAnimationKey **>(&adjustedKeys),
            m_uiNumKeys, fStartTime, fEndTime);
        m_pkKeys = adjustedKeys;
    }
}

namespace CreateNS_NiRotData {

NiObject * Create() {
    return NiRotData::CreateObject();
}

}  // namespace CreateNS_NiRotData

void NiRotData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiRotData::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}
