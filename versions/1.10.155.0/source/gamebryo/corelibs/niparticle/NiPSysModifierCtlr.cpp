#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"

NiPSysModifierCtlr::NiPSysModifierCtlr(const BSFixedString &kModifierName) {
    m_pkModifier = 0;
    SetModifierName(kModifierName);
}

NiPSysModifierCtlr::NiPSysModifierCtlr() {
    m_pkModifier = 0;
}

NiPSysModifierCtlr::~NiPSysModifierCtlr() {}

void NiPSysModifierCtlr::SetTarget(NiObjectNET *pkTarget) {
    m_pkModifier = 0;
    NiTimeController::SetTarget(pkTarget);
    if (m_pkTarget)
        GetModifierPointerFromName();
}

void NiPSysModifierCtlr::HandleReset() {
}

const char *NiPSysModifierCtlr::GetCtlrID() {
    return m_kModifierName.QString();
}

void NiPSysModifierCtlr::CopyMembers(NiPSysModifierCtlr *pkDest, NiCloningProcess &kCloning) {
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
    pkDest->SetModifierName(m_kModifierName);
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

void NiPSysModifierCtlr::PostLinkObject(NiStream &kStream) {
    NiObject::PostLinkObject(kStream);
    if (m_pkTarget)
        GetModifierPointerFromName();
}

bool NiPSysModifierCtlr::RegisterStreamables(NiStream &kStream) {
    return NiSingleInterpController::RegisterStreamables(kStream);
}

void NiPSysModifierCtlr::SaveBinary(NiStream &kStream) {
    NiSingleInterpController::SaveBinary(kStream);
    kStream.SaveFixedString(m_kModifierName);
}

bool NiPSysModifierCtlr::IsEqual(NiObject *pkObject) {
    if (!NiSingleInterpController::IsEqual(pkObject))
        return false;
    if ((m_pkModifier && !static_cast<NiPSysModifierCtlr *>(pkObject)->m_pkModifier) || (!m_pkModifier
        && static_cast<NiPSysModifierCtlr *>(pkObject)->m_pkModifier))
        return false;
    if (m_pkModifier && static_cast<NiPSysModifierCtlr *>(pkObject)->m_pkModifier
        && !m_pkModifier->IsEqual(static_cast<NiPSysModifierCtlr *>(pkObject)->m_pkModifier))
        return false;
    if (operator!=(m_kModifierName, static_cast<NiPSysModifierCtlr *>(pkObject)->m_kModifierName))
        return false;
    return true;
}
