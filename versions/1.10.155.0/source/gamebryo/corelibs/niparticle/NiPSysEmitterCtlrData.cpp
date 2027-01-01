#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niboolkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterctlrdata.h"

NiPSysEmitterCtlrData::NiPSysEmitterCtlrData() {
    m_uiNumBirthRateKeys = 0;
    m_pkBirthRateKeys = 0;
    m_eBirthRateKeyType = NiAnimationKey::NOINTERP;
    m_ucBirthRateSize = 0;
    m_uiNumEmitterActiveKeys = 0;
    m_pkEmitterActiveKeys = 0;
    m_eEmitterActiveKeyType = NiAnimationKey::NOINTERP;
    m_ucEmitterActiveSize = 0;
}

void NiPSysEmitterCtlrData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    if (m_uiNumBirthRateKeys > 0) {
        NiFloatKey * item = m_pkBirthRateKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY, m_eBirthRateKeyType,
            *reinterpret_cast<NiAnimationKey **>(&item), m_uiNumBirthRateKeys, fStartTime, fEndTime);
        m_pkBirthRateKeys = item;
    }
    if (m_uiNumEmitterActiveKeys > 0) {
        NiBoolKey * item2 = m_pkEmitterActiveKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::BOOLKEY, m_eEmitterActiveKeyType,
            *reinterpret_cast<NiAnimationKey **>(&item2), m_uiNumEmitterActiveKeys, fStartTime, fEndTime);
    }
}

namespace CreateNS_NiPSysEmitterCtlrData {

NiObject * Create() {
    return NiPSysEmitterCtlrData::CreateObject();
}

}  // namespace CreateNS_NiPSysEmitterCtlrData

void NiPSysEmitterCtlrData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiPSysEmitterCtlrData::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}
