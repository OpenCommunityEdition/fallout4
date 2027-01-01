#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysinitialrotspeedvarctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysrotationmodifier.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysInitialRotSpeedVarCtlr::NiPSysInitialRotSpeedVarCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysInitialRotSpeedVarCtlr::NiPSysInitialRotSpeedVarCtlr() {
}

void NiPSysInitialRotSpeedVarCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysRotationModifier *>(m_pkModifier)->GetInitialRotSpeedVar();
}

void NiPSysInitialRotSpeedVarCtlr::SetTargetFloatValue(float fValue) {
    static_cast<NiPSysRotationModifier *>(m_pkModifier)->SetInitialRotSpeedVar(fValue);
}

NiObject *NiPSysInitialRotSpeedVarCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysInitialRotSpeedVarCtlr *pPSysInitialRotSpeedVarCtlr = new NiPSysInitialRotSpeedVarCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysInitialRotSpeedVarCtlr, kCloning);
    return pPSysInitialRotSpeedVarCtlr;
}

void NiPSysInitialRotSpeedVarCtlr::CopyMembers(NiPSysInitialRotSpeedVarCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysInitialRotSpeedVarCtlr {

NiObject *Create() {
    return NiPSysInitialRotSpeedVarCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysInitialRotSpeedVarCtlr

NiObject *NiPSysInitialRotSpeedVarCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysInitialRotSpeedVarCtlr;
    return pObject;
}

void NiPSysInitialRotSpeedVarCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysInitialRotSpeedVarCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysInitialRotSpeedVarCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysInitialRotSpeedVarCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysInitialRotSpeedVarCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
