#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysinitialrotanglevarctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysrotationmodifier.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysInitialRotAngleVarCtlr::NiPSysInitialRotAngleVarCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysInitialRotAngleVarCtlr::NiPSysInitialRotAngleVarCtlr() {
}

void NiPSysInitialRotAngleVarCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysRotationModifier *>(m_pkModifier)->GetInitialRotAngleVar();
}

void NiPSysInitialRotAngleVarCtlr::SetTargetFloatValue(float fValue) {
    static_cast<NiPSysRotationModifier *>(m_pkModifier)->SetInitialRotAngleVar(fValue);
}

NiObject *NiPSysInitialRotAngleVarCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysInitialRotAngleVarCtlr *pPSysInitialRotAngleVarCtlr = new NiPSysInitialRotAngleVarCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysInitialRotAngleVarCtlr, kCloning);
    return pPSysInitialRotAngleVarCtlr;
}

void NiPSysInitialRotAngleVarCtlr::CopyMembers(NiPSysInitialRotAngleVarCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysInitialRotAngleVarCtlr {

NiObject *Create() {
    return NiPSysInitialRotAngleVarCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysInitialRotAngleVarCtlr

NiObject *NiPSysInitialRotAngleVarCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysInitialRotAngleVarCtlr;
    return pObject;
}

void NiPSysInitialRotAngleVarCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysInitialRotAngleVarCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysInitialRotAngleVarCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysInitialRotAngleVarCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysInitialRotAngleVarCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
