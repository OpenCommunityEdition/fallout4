#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiColorData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    unsigned int uiValue = m_uiNumKeys;
    if (uiValue <= 0)
        return;
    NiColorKey * pColorKey = m_pkKeys;
    NiAnimationKey::KeyType eValue = m_eType;
    NiAnimationKey * pkKeys = pColorKey;
    NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::COLORKEY, eValue, pkKeys, m_uiNumKeys, fStartTime, fEndTime);
    NiColorKey * pColorKey2 = static_cast<NiColorKey *>(pkKeys);
    m_pkKeys = pColorKey2;
}

namespace CreateNS_NiColorData {

NiObject * Create() {
    return NiColorData::CreateObject();
}

}  // namespace CreateNS_NiColorData

void NiColorData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiColorData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}
