#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"

NiPSysModifierCtlr::NiPSysModifierCtlr(const BSFixedString &kModifierName) {
    m_pkModifier = 0;
    m_kModifierName = kModifierName;
}

NiPSysModifierCtlr::NiPSysModifierCtlr() {
    m_pkModifier = 0;
}

void NiPSysModifierCtlr::HandleReset() {
}

const char * NiPSysModifierCtlr::GetCtlrID() {
    return m_kModifierName.QString();
}

void NiPSysModifierCtlr::LoadBinary(NiStream &kStream) {
    NiSingleInterpController::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x14010001)
        kStream.LoadCStringAsFixedString(m_kModifierName);
    else
        kStream.LoadFixedString(m_kModifierName);
}

void NiPSysModifierCtlr::LinkObject(NiStream &kStream) {
    NiSingleInterpController::LinkObject(kStream);
}

bool NiPSysModifierCtlr::RegisterStreamables(NiStream &kStream) {
    return NiSingleInterpController::RegisterStreamables(kStream);
}

void NiPSysModifierCtlr::SaveBinary(NiStream &kStream) {
    NiSingleInterpController::SaveBinary(kStream);
    kStream.SaveFixedString(m_kModifierName);
}
