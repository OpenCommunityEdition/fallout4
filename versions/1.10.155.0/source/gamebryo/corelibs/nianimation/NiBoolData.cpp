#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nibooldata.h"
#include "gamebryo/corelibs/nianimation/niboolkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiBoolData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    unsigned int uiValue = m_uiNumKeys;
    if (uiValue <= 0)
        return;
    NiBoolKey * pBoolKey = m_pkKeys;
    NiAnimationKey::KeyType eValue = m_eType;
    NiAnimationKey * pkKeys = pBoolKey;
    NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::BOOLKEY, eValue, pkKeys, m_uiNumKeys, fStartTime, fEndTime);
    NiBoolKey * pBoolKey2 = static_cast<NiBoolKey *>(pkKeys);
    m_pkKeys = pBoolKey2;
}

namespace CreateNS_NiBoolData {

NiObject * Create() {
    return NiBoolData::CreateObject();
}

}  // namespace CreateNS_NiBoolData

void NiBoolData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiBoolData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}
