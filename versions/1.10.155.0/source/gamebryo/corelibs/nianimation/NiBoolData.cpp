#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nibooldata.h"
#include "gamebryo/corelibs/nianimation/niboolkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiBoolData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    if (m_uiNumKeys <= 0)
        return;
    NiBoolKey *pBoolKey = m_pkKeys;
    NiAnimationKey::KeyType eValue = m_eType;
    NiAnimationKey *pkKeys = pBoolKey;
    NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::BOOLKEY, eValue, pkKeys, m_uiNumKeys, fStartTime, fEndTime);
    m_pkKeys = static_cast<NiBoolKey *>(pkKeys);
}

namespace CreateNS_NiBoolData {

NiObject *Create() {
    return NiBoolData::CreateObject();
}

}  // namespace CreateNS_NiBoolData

NiObject *NiBoolData::CreateObject() {
    AutoMemContext tempMemContext5(MC_GB_ANIMATION, false, __FILE__, __LINE__);
    return new NiBoolData;
}

void NiBoolData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiBoolData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}
