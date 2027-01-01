#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterdeclinationvarctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysEmitterDeclinationVarCtlr::NiPSysEmitterDeclinationVarCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysEmitterDeclinationVarCtlr::NiPSysEmitterDeclinationVarCtlr() {
}

void NiPSysEmitterDeclinationVarCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysEmitter *>(m_pkModifier)->GetDeclinationVar();
}

void NiPSysEmitterDeclinationVarCtlr::SetTargetFloatValue(float fValue) {
    static_cast<NiPSysEmitter *>(m_pkModifier)->SetDeclinationVar(fValue);
}

NiObject *NiPSysEmitterDeclinationVarCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysEmitterDeclinationVarCtlr *pPSysEmitterDeclinationVarCtlr = new NiPSysEmitterDeclinationVarCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysEmitterDeclinationVarCtlr, kCloning);
    return pPSysEmitterDeclinationVarCtlr;
}

void NiPSysEmitterDeclinationVarCtlr::CopyMembers(NiPSysEmitterDeclinationVarCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysEmitterDeclinationVarCtlr {

NiObject *Create() {
    return NiPSysEmitterDeclinationVarCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysEmitterDeclinationVarCtlr

NiObject *NiPSysEmitterDeclinationVarCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysEmitterDeclinationVarCtlr;
    return pObject;
}

void NiPSysEmitterDeclinationVarCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysEmitterDeclinationVarCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysEmitterDeclinationVarCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysEmitterDeclinationVarCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysEmitterDeclinationVarCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
