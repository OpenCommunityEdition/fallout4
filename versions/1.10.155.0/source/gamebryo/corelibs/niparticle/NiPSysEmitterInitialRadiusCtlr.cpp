#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterinitialradiusctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysEmitterInitialRadiusCtlr::NiPSysEmitterInitialRadiusCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysEmitterInitialRadiusCtlr::NiPSysEmitterInitialRadiusCtlr() {
}

void NiPSysEmitterInitialRadiusCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysEmitter *>(m_pkModifier)->GetInitialRadius();
}

void NiPSysEmitterInitialRadiusCtlr::SetTargetFloatValue(float fValue) {
    static_cast<NiPSysEmitter *>(m_pkModifier)->SetInitialRadius(fValue);
}

NiObject *NiPSysEmitterInitialRadiusCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysEmitterInitialRadiusCtlr *pPSysEmitterInitialRadiusCtlr = new NiPSysEmitterInitialRadiusCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysEmitterInitialRadiusCtlr, kCloning);
    return pPSysEmitterInitialRadiusCtlr;
}

void NiPSysEmitterInitialRadiusCtlr::CopyMembers(NiPSysEmitterInitialRadiusCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysEmitterInitialRadiusCtlr {

NiObject *Create() {
    return NiPSysEmitterInitialRadiusCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysEmitterInitialRadiusCtlr

NiObject *NiPSysEmitterInitialRadiusCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysEmitterInitialRadiusCtlr;
    return pObject;
}

void NiPSysEmitterInitialRadiusCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysEmitterInitialRadiusCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysEmitterInitialRadiusCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysEmitterInitialRadiusCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysEmitterInitialRadiusCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
