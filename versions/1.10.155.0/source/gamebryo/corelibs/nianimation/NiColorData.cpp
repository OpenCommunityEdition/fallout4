#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiColorData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    if (m_uiNumKeys <= 0)
        return;
    NiColorKey *pColorKey = m_pkKeys;
    NiAnimationKey::KeyType eValue = m_eType;
    NiAnimationKey *pkKeys = pColorKey;
    NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::COLORKEY, eValue, pkKeys, m_uiNumKeys, fStartTime, fEndTime);
    m_pkKeys = static_cast<NiColorKey *>(pkKeys);
}

namespace CreateNS_NiColorData {

NiObject *Create() {
    return NiColorData::CreateObject();
}

}  // namespace CreateNS_NiColorData

void NiColorData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiColorData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}
