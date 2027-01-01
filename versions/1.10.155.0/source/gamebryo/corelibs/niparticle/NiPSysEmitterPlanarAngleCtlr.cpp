#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterplanaranglectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysEmitterPlanarAngleCtlr::NiPSysEmitterPlanarAngleCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysEmitterPlanarAngleCtlr::NiPSysEmitterPlanarAngleCtlr() {
}

void NiPSysEmitterPlanarAngleCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysEmitter *>(m_pkModifier)->GetPlanarAngle();
}

void NiPSysEmitterPlanarAngleCtlr::SetTargetFloatValue(float fValue) {
    static_cast<NiPSysEmitter *>(m_pkModifier)->SetPlanarAngle(fValue);
}

NiObject *NiPSysEmitterPlanarAngleCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysEmitterPlanarAngleCtlr *pPSysEmitterPlanarAngleCtlr = new NiPSysEmitterPlanarAngleCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysEmitterPlanarAngleCtlr, kCloning);
    return pPSysEmitterPlanarAngleCtlr;
}

void NiPSysEmitterPlanarAngleCtlr::CopyMembers(NiPSysEmitterPlanarAngleCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysEmitterPlanarAngleCtlr {

NiObject *Create() {
    return NiPSysEmitterPlanarAngleCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysEmitterPlanarAngleCtlr

NiObject *NiPSysEmitterPlanarAngleCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysEmitterPlanarAngleCtlr;
    return pObject;
}

void NiPSysEmitterPlanarAngleCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysEmitterPlanarAngleCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysEmitterPlanarAngleCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysEmitterPlanarAngleCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysEmitterPlanarAngleCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
