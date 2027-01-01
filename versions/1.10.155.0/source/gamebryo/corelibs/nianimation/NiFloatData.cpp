#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "NiFloatData.cpp"

void NiFloatData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    if (m_uiNumKeys > 0) {
        NiAnimationKey *pPkKeys = m_pkKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY, m_eType, pPkKeys, m_uiNumKeys, fStartTime, fEndTime);
        m_pkKeys = static_cast<NiFloatKey *>(pPkKeys);
    }
}

namespace CreateNS_NiFloatData {

NiObject *Create() {
    return NiFloatData::CreateObject();
}

}  // namespace CreateNS_NiFloatData

NiObject *NiFloatData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 105);
    return new NiFloatData;
}

void NiFloatData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiFloatData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}
