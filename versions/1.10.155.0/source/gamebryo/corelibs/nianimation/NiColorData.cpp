#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiColorData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    if (m_uiNumKeys > 0) {
        NiAnimationKey *pPkKeys = m_pkKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::COLORKEY, m_eType, pPkKeys, m_uiNumKeys, fStartTime, fEndTime);
        m_pkKeys = static_cast<NiColorKey *>(pPkKeys);
    }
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
