#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterplanaranglevarctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysEmitterPlanarAngleVarCtlr::NiPSysEmitterPlanarAngleVarCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysEmitterPlanarAngleVarCtlr::NiPSysEmitterPlanarAngleVarCtlr() {
}

void NiPSysEmitterPlanarAngleVarCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysEmitter *>(m_pkModifier)->GetPlanarAngleVar();
}

void NiPSysEmitterPlanarAngleVarCtlr::SetTargetFloatValue(float fValue) {
    static_cast<NiPSysEmitter *>(m_pkModifier)->SetPlanarAngleVar(fValue);
}

NiObject *NiPSysEmitterPlanarAngleVarCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysEmitterPlanarAngleVarCtlr *pPSysEmitterPlanarAngleVarCtlr = new NiPSysEmitterPlanarAngleVarCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysEmitterPlanarAngleVarCtlr, kCloning);
    return pPSysEmitterPlanarAngleVarCtlr;
}

void NiPSysEmitterPlanarAngleVarCtlr::CopyMembers(NiPSysEmitterPlanarAngleVarCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysEmitterPlanarAngleVarCtlr {

NiObject *Create() {
    return NiPSysEmitterPlanarAngleVarCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysEmitterPlanarAngleVarCtlr

NiObject *NiPSysEmitterPlanarAngleVarCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysEmitterPlanarAngleVarCtlr;
    return pObject;
}

void NiPSysEmitterPlanarAngleVarCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysEmitterPlanarAngleVarCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysEmitterPlanarAngleVarCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysEmitterPlanarAngleVarCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysEmitterPlanarAngleVarCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
