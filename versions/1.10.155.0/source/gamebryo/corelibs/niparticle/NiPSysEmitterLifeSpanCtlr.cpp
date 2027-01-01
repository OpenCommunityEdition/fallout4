#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterlifespanctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysEmitterLifeSpanCtlr::NiPSysEmitterLifeSpanCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysEmitterLifeSpanCtlr::NiPSysEmitterLifeSpanCtlr() {
}

void NiPSysEmitterLifeSpanCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysEmitter *>(m_pkModifier)->GetLifeSpan();
}

void NiPSysEmitterLifeSpanCtlr::SetTargetFloatValue(float fValue) {
    static_cast<NiPSysEmitter *>(m_pkModifier)->SetLifeSpan(fValue);
}

NiObject *NiPSysEmitterLifeSpanCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysEmitterLifeSpanCtlr *pPSysEmitterLifeSpanCtlr = new NiPSysEmitterLifeSpanCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysEmitterLifeSpanCtlr, kCloning);
    return pPSysEmitterLifeSpanCtlr;
}

void NiPSysEmitterLifeSpanCtlr::CopyMembers(NiPSysEmitterLifeSpanCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysEmitterLifeSpanCtlr {

NiObject *Create() {
    return NiPSysEmitterLifeSpanCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysEmitterLifeSpanCtlr

NiObject *NiPSysEmitterLifeSpanCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysEmitterLifeSpanCtlr;
    return pObject;
}

void NiPSysEmitterLifeSpanCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysEmitterLifeSpanCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysEmitterLifeSpanCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysEmitterLifeSpanCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysEmitterLifeSpanCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
