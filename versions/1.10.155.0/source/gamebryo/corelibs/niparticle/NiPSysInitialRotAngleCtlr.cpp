#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysinitialrotanglectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysrotationmodifier.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysInitialRotAngleCtlr::NiPSysInitialRotAngleCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysInitialRotAngleCtlr::NiPSysInitialRotAngleCtlr() {
}

void NiPSysInitialRotAngleCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysRotationModifier *>(m_pkModifier)->GetInitialRotAngle();
}

void NiPSysInitialRotAngleCtlr::SetTargetFloatValue(float fValue) {
    static_cast<NiPSysRotationModifier *>(m_pkModifier)->SetInitialRotAngle(fValue);
}

NiObject *NiPSysInitialRotAngleCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysInitialRotAngleCtlr *pPSysInitialRotAngleCtlr = new NiPSysInitialRotAngleCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysInitialRotAngleCtlr, kCloning);
    return pPSysInitialRotAngleCtlr;
}

void NiPSysInitialRotAngleCtlr::CopyMembers(NiPSysInitialRotAngleCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysInitialRotAngleCtlr {

NiObject *Create() {
    return NiPSysInitialRotAngleCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysInitialRotAngleCtlr

NiObject *NiPSysInitialRotAngleCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysInitialRotAngleCtlr;
    return pObject;
}

void NiPSysInitialRotAngleCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysInitialRotAngleCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysInitialRotAngleCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysInitialRotAngleCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysInitialRotAngleCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
