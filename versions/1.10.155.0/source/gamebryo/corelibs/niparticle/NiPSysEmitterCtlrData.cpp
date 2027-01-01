#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterctlrdata.h"

#undef BS_FILE
#define BS_FILE "NiPSysEmitterCtlrData.cpp"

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

NiObject *NiPSysEmitterCtlrData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 81);
    return new NiPSysEmitterCtlrData;
}

void NiPSysEmitterCtlrData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiPSysEmitterCtlrData::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}
