#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiFloatData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    if (m_uiNumKeys > 0) {
        NiFloatKey * slot = m_pkKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY, m_eType, *reinterpret_cast<NiAnimationKey **>(&slot),
            m_uiNumKeys, fStartTime, fEndTime);
        m_pkKeys = slot;
    }
}

namespace CreateNS_NiFloatData {

NiObject * Create() {
    return NiFloatData::CreateObject();
}

}  // namespace CreateNS_NiFloatData

void NiFloatData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiFloatData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}
