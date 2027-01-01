#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niposdata.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiPosData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    unsigned int uiValue = m_uiNumKeys;
    if (uiValue <= 0)
        return;
    NiPosKey * pPosKey = m_pkKeys;
    NiAnimationKey::KeyType eValue = m_eType;
    NiAnimationKey * pkKeys = pPosKey;
    NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::POSKEY, eValue, pkKeys, m_uiNumKeys, fStartTime, fEndTime);
    NiPosKey * pPosKey2 = static_cast<NiPosKey *>(pkKeys);
    m_pkKeys = pPosKey2;
}

namespace CreateNS_NiPosData {

NiObject * Create() {
    return NiPosData::CreateObject();
}

}  // namespace CreateNS_NiPosData

void NiPosData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiPosData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}
