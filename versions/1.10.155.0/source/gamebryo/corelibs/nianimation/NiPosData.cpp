#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niposdata.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiPosData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    if (m_uiNumKeys > 0) {
        NiAnimationKey *pPkKeys = m_pkKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::POSKEY, m_eType, pPkKeys, m_uiNumKeys, fStartTime, fEndTime);
        m_pkKeys = static_cast<NiPosKey *>(pPkKeys);
    }
}

namespace CreateNS_NiPosData {

NiObject *Create() {
    return NiPosData::CreateObject();
}

}  // namespace CreateNS_NiPosData

NiObject *NiPosData::CreateObject() {
    AutoMemContext tempMemContext5(MC_GB_ANIMATION, false, __FILE__, __LINE__);
    return new NiPosData;
}

void NiPosData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiPosData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}
