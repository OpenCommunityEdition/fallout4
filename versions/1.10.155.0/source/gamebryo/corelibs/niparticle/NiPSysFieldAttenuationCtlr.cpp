#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldattenuationctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysFieldAttenuationCtlr::NiPSysFieldAttenuationCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysFieldAttenuationCtlr::NiPSysFieldAttenuationCtlr() {
}

void NiPSysFieldAttenuationCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysFieldModifier *>(m_pkModifier)->GetAttenuation();
}

void NiPSysFieldAttenuationCtlr::SetTargetFloatValue(float fValue) {
    static_cast<NiPSysFieldModifier *>(m_pkModifier)->SetAttenuation(fValue);
}

NiObject *NiPSysFieldAttenuationCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysFieldAttenuationCtlr *pPSysFieldAttenuationCtlr = new NiPSysFieldAttenuationCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysFieldAttenuationCtlr, kCloning);
    return pPSysFieldAttenuationCtlr;
}

void NiPSysFieldAttenuationCtlr::CopyMembers(NiPSysFieldAttenuationCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysFieldAttenuationCtlr {

NiObject *Create() {
    return NiPSysFieldAttenuationCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysFieldAttenuationCtlr

NiObject *NiPSysFieldAttenuationCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysFieldAttenuationCtlr;
    return pObject;
}

void NiPSysFieldAttenuationCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysFieldAttenuationCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysFieldAttenuationCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysFieldAttenuationCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysFieldAttenuationCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
