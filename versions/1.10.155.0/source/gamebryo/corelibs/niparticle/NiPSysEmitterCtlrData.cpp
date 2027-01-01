#include "gamebryo/corelibs/nianimation/nianimationkey.h"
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

namespace CreateNS_NiPSysEmitterCtlrData {

NiObject *Create() {
    return NiPSysEmitterCtlrData::CreateObject();
}

}  // namespace CreateNS_NiPSysEmitterCtlrData

void NiPSysEmitterCtlrData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiPSysEmitterCtlrData::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}
