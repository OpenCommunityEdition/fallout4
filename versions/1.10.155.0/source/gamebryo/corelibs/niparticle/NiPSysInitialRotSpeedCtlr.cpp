#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysinitialrotspeedctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysrotationmodifier.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysInitialRotSpeedCtlr::NiPSysInitialRotSpeedCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysInitialRotSpeedCtlr::NiPSysInitialRotSpeedCtlr() {
}

void NiPSysInitialRotSpeedCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysRotationModifier *>(m_pkModifier)->GetInitialRotSpeed();
}

void NiPSysInitialRotSpeedCtlr::SetTargetFloatValue(float fValue) {
    static_cast<NiPSysRotationModifier *>(m_pkModifier)->SetInitialRotSpeed(fValue);
}

NiObject *NiPSysInitialRotSpeedCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysInitialRotSpeedCtlr *pPSysInitialRotSpeedCtlr = new NiPSysInitialRotSpeedCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysInitialRotSpeedCtlr, kCloning);
    return pPSysInitialRotSpeedCtlr;
}

void NiPSysInitialRotSpeedCtlr::CopyMembers(NiPSysInitialRotSpeedCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysInitialRotSpeedCtlr {

NiObject *Create() {
    return NiPSysInitialRotSpeedCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysInitialRotSpeedCtlr

void NiPSysInitialRotSpeedCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysInitialRotSpeedCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysInitialRotSpeedCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysInitialRotSpeedCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysInitialRotSpeedCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
