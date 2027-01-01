#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nirotdata.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "NiRotData.cpp"

NiRotData::NiRotData() : m_uiNumKeys(0), m_pkKeys(0), m_eType(NiAnimationKey::NOINTERP), m_ucKeySize(0) {}

void NiRotData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    if (m_uiNumKeys > 0) {
        NiAnimationKey *pPkKeys = m_pkKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::POSKEY, m_eType, pPkKeys, m_uiNumKeys, fStartTime, fEndTime);
        m_pkKeys = static_cast<NiRotKey *>(pPkKeys);
    }
}

namespace CreateNS_NiRotData {

NiObject *Create() {
    return NiRotData::CreateObject();
}

}  // namespace CreateNS_NiRotData

NiObject *NiRotData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 108);
    return new NiRotData;
}

void NiRotData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiRotData::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}
