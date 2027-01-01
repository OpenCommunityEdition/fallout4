#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysgravitymodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysgravitystrengthctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysGravityStrengthCtlr::NiPSysGravityStrengthCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysGravityStrengthCtlr::NiPSysGravityStrengthCtlr() {
}

void NiPSysGravityStrengthCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysGravityModifier *>(m_pkModifier)->GetStrength();
}

void NiPSysGravityStrengthCtlr::SetTargetFloatValue(float fValue) {
    NiPSysModifier *nested = m_pkModifier;
    static_cast<NiPSysGravityModifier *>(nested)->SetStrength(fValue);
}

NiObject *NiPSysGravityStrengthCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysGravityStrengthCtlr *pPSysGravityStrengthCtlr = new NiPSysGravityStrengthCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysGravityStrengthCtlr, kCloning);
    return pPSysGravityStrengthCtlr;
}

void NiPSysGravityStrengthCtlr::CopyMembers(NiPSysGravityStrengthCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysGravityStrengthCtlr {

NiObject *Create() {
    return NiPSysGravityStrengthCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysGravityStrengthCtlr

NiObject *NiPSysGravityStrengthCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysGravityStrengthCtlr;
    return pObject;
}

void NiPSysGravityStrengthCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysGravityStrengthCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysGravityStrengthCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysGravityStrengthCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysGravityStrengthCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
